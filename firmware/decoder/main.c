#include <lpc214x.h>
#include <string.h>
#include "../drivers/uart.h"

   #define LCD_DATA_MASK 0x003F0000 // P1.18 - P1.21
   #define RS (1 << 16)
   #define EN (1 << 17)

   // Delay ~1ms
   void delay_ms(unsigned int ms) {
      unsigned int i, j;
      for (i = 0; i < ms; i++)
         for (j = 0; j < 6000; j++);
   }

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
  IO1DIR |= LCD_DATA_MASK | RS | EN;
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

// Morse lookup table
const char* morse_table_alpha[26] = {
   ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
   "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
   "..-", "...-", ".--", "-..-", "-.--", "--.."
};

const char* morse_table_number[10] = {
   "-----", ".----", "..---", "...--", "....-", ".....",
   "-....", "--...", "---..", "----."
};

// UART0 Initialization (Receiver)
void uart0_init() {
   PINSEL0 |= 0x00000005; // Enable TxD0 and RxD0
   U0LCR = 0x83;
   U0DLM = 0x00;
   U0DLL = 78; // 9600 baud
   U0LCR = 0x03;
}

char uart0_getchar() {

    while (!(U0LSR & 0x01));
    return U0RBR;
}

char decode_morse(const char* code) {
  int i;
  for (i = 0; i < 26; i++) {
     if (strcmp(code, morse_table_alpha[i]) == 0) {
         return 'A' + i;
     }
  }
  for (i = 0; i < 10; i++) {
     if (strcmp(code, morse_table_number[i]) == 0) {
         return '0' + i;
     }
  }
  return '?';
}

int main() {
   char morse_buffer[10];
   int buf_index = 0;
   char ch;
   char decoded;

    lcd_init();
    uart0_init();

    lcd_string("Decoder Ready");
    delay_ms(1500);
    lcd_cmd(0x01);

    while (1) {
      ch = uart0_getchar();

      if (ch == ' ' || ch == '\n' || ch == '\r') {
         morse_buffer[buf_index] = '\0';
         decoded = decode_morse(morse_buffer);
         lcd_data(decoded);
         buf_index = 0;
      } else {
         if (buf_index < sizeof(morse_buffer) - 1) {

                       morse_buffer[buf_index++] = ch;
                   }
               }
           }
       }
