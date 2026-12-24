
#include <lpc214x.h>
#include <string.h>
#include "../drivers/uart.h"
// Delay function (~1ms delay)
void delay_ms(unsigned int ms) {
   unsigned int i, j;
   for (i = 0; i < ms; i++)
      for (j = 0; j < 6000; j++);
}

// Define Speaker pin (P0.25)
#define SPEAKER (1 << 25)

// UART0 Initialization
void uart0_init() {
   PINSEL0 |= 0x00000005; // Enable TxD0 and RxD0
   U0LCR = 0x83;
   U0DLM = 0x00;
   U0DLL = 78;          // 9600 baud rate
   U0LCR = 0x03;
}

// UART0 Receive
char uart0_getchar() {
   while (!(U0LSR & 0x01));
   return U0RBR;
}

// UART1 Initialization (for sending to decoder)
void uart1_init() {
   PINSEL0 |= 0x00050000; // Enable TxD1 (P0.8), RxD1 (P0.9)
   U1LCR = 0x83;
   U1DLM = 0x00;
   U1DLL = 78;          // 9600 baud
   U1LCR = 0x03;
}

// UART1 Send String
void uart1_sendstring(const char* str) {
   while (*str) {

      while (!(U1LSR & 0x20)); // Wait for THR empty
      U1THR = *str++;
    }
    while (!(U1LSR & 0x20));
    U1THR = '\n'; // Optional end line
}

// LCD Macros and Pins (4-bit mode, P1.18 - P1.21)
#define LCD_DATA_MASK 0x003F0000
#define RS (1 << 16)
#define EN (1 << 17)

void lcd_strobe() {
  IOSET1 = EN;
  delay_ms(1);
  IOCLR1 = EN;
  delay_ms(1);
}

void lcd_cmd(unsigned char cmd) {
  IOCLR1 = LCD_DATA_MASK;
  IOCLR1 = RS;
  IOCLR1 = 0x003C0000;
  IOSET1 = ((cmd >> 4) & 0x0F) << 18;
  lcd_strobe();
  IOCLR1 = 0x003C0000;
  IOSET1 = (cmd & 0x0F) << 18;
  lcd_strobe();
  delay_ms(2);
}

void lcd_data(unsigned char data) {
  IOCLR1 = LCD_DATA_MASK;
  IOSET1 = RS;
  IOCLR1 = 0x003C0000;
  IOSET1 = ((data >> 4) & 0x0F) << 18;
  lcd_strobe();
  IOCLR1 = 0x003C0000;
  IOSET1 = (data & 0x0F) << 18;
  lcd_strobe();
  delay_ms(2);
}

void lcd_init() {
  IO1DIR |= LCD_DATA_MASK;
  delay_ms(20);
  lcd_cmd(0x02);
  lcd_cmd(0x28);
  lcd_cmd(0x0C);
  lcd_cmd(0x06);
  lcd_cmd(0x01);
}

void lcd_string(char *str) {
  while (*str) {
     lcd_data(*str++);
  }
}

// Morse Lookup Tables
const char* morse_table_alpha[26] = {
   ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
   "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
   "..-", "...-", ".--", "-..-", "-.--", "--.."
};

const char* morse_table_number[10] = {
   "-----", ".----", "..---", "...--", "....-", ".....",
   "-....", "--...", "---..", "----."
};

// Timer0 for sound
void timer0_init() {
   T0CTCR = 0x0;
   T0PR = 0;
   T0MR0 = 6000;
   T0MCR = 3;
   T0TCR = 1;
}

void tone_on() {
  IOSET0 = SPEAKER;
  while (!(T0IR & 0x01));
  T0IR = 1;

    IOCLR0 = SPEAKER;
    while (!(T0IR & 0x01));
    T0IR = 1;
}

void beep(unsigned int duration_ms) {
  unsigned int t;
  for (t = 0; t < duration_ms; t += 2) {
     tone_on();
  }
}

void play_morse(const char* code) {
  while (*code) {
     if (*code == '.') {
        beep(100);
     } else if (*code == '-') {
        beep(300);
     }
     delay_ms(200);
     code++;
  }
  delay_ms(400);
}

void uart0_getstring_with_display(char* buffer, int max_len) {
  char ch;
  int i = 0;
  int j;
  int start;

    lcd_cmd(0x01);
    lcd_string("Enter:");
    lcd_cmd(0xC0);

    while (i < max_len - 1) {
      ch = uart0_getchar();
      if (ch == '\r' || ch == '\n') break;

      buffer[i++] = ch;
      buffer[i] = '\0';

        start = (i <= 32) ? 0 : i - 32;

        lcd_cmd(0x01);
        lcd_cmd(0x80);
        for (j = 0; j < 16 && buffer[start + j] != '\0'; j++) {
           lcd_data(buffer[start + j]);
        }

        lcd_cmd(0xC0);
        for (j = 16; j < 32 && buffer[start + j] != '\0'; j++) {
           lcd_data(buffer[start + j]);
        }
    }

    buffer[i] = '\0';
}

int main() {
   char input[64];
   int i;
   char c;
   const char* morse;

    PINSEL1 &= ~(3 << 18);
    IO0DIR |= SPEAKER;

    lcd_init();
    uart0_init();
    timer0_init();
    uart1_init(); // Initialize UART1 for decoder comm

    lcd_string("Morse Generator");
    delay_ms(1500);
    lcd_cmd(0x01);

    while (1) {
      lcd_cmd(0x01);
      lcd_string("Enter Word:");
      lcd_cmd(0xC0);

        uart0_getstring_with_display(input, 64);

        delay_ms(1000);
        lcd_cmd(0x01);

        for (i = 0; input[i] != '\0'; i++) {
           c = input[i];

            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
               if (c >= 'a' && c <= 'z') c -= 32;

              lcd_cmd(0x01);
              lcd_data(c);
              lcd_cmd(0xC0);

              if (c >= 'A' && c <= 'Z') {
                 morse = morse_table_alpha[c - 'A'];
              } else {
                 morse = morse_table_number[c - '0'];
              }

              lcd_string((char*)morse);
              play_morse(morse);
              uart1_sendstring(morse);
               uart1_putchar('\n'); // Send Morse to decoder

            } else if (c == ' ') {
               delay_ms(600);
            } else {
               lcd_cmd(0x01);
               lcd_string("Invalid Input");
               delay_ms(1000);
            }
        }

        delay_ms(1000);
        lcd_cmd(0x01);
    }
}
