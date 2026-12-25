#include "../uart.h"
#include "../lcd.h"
#include "../timer.h"
#include "../speaker.h"
#include "../common/morse.h"

#define INPUT_SIZE 64U

static void send_token(const char *token)
{
    uart1_sendstring(token);
    uart1_putchar('\n');
}

static unsigned int read_input(char *input, unsigned int *last_errors)
{
    unsigned int n = 0U;
    unsigned int error = 0U;
    unsigned int current;
    char ch;
    do
    {
        ch = uart0_getchar();
        current = uart0_rx_errors();
        if (current != *last_errors)
        {
            error = 1U;
            *last_errors = current;
        }
        if (ch == '\r' || ch == '\n')
            break;
        if (n < INPUT_SIZE - 1U)
        {
            input[n++] = ch;
            if (n <= 16U)
                lcd_data((unsigned char)ch);
        }
        else
            error = 1U;
    } while (1);
    input[n] = '\0';
    if (error)
    {
        lcd_cmd(0x01U);
        lcd_string("Input too long");
        lcd_cmd(0xC0U);
        lcd_string("or RX error");
        timer0_delay_ms(1000U);
        return 0U;
    }
    return n;
}

int main(void)
{
    char input[INPUT_SIZE];
    unsigned int n, i, gap, last_errors = 0U;
    const char *code;
    timer0_init();
    lcd_init();
    speaker_init();
    uart1_init();
    uart0_init();

    while (1)
    {
        lcd_cmd(0x01U);
        lcd_string("Enter text:");
        lcd_cmd(0xC0U);
        n = read_input(input, &last_errors);
        gap = 0U;

        for (i = 0U; i < n; ++i)
        {
            code = morse_encode(input[i]);
            if (code == 0)
            {
                lcd_cmd(0x01U);
                lcd_string("Invalid input");
                timer0_delay_ms(500U);
                continue;
            }
            if (*code == '/')
            {
                send_token(code);
                gap = 7U;
                continue;
            }
            lcd_cmd(0x01U);
            lcd_data((unsigned char)morse_decode(code));
            lcd_cmd(0xC0U);
            lcd_string(code);
            timer0_delay_ms(gap * MORSE_UNIT_MS);
            speaker_play_morse(code);
            send_token(code);
            gap = 3U;
        }
    }
}
