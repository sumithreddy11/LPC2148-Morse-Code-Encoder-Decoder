#include "../uart.h"
#include "../lcd.h"
#include "../timer.h"
#include "../common/morse.h"

int main(void)
{
    morse_parser_t parser;
    unsigned int col = 0U;
    unsigned int row = 0U;
    unsigned int last_errors = 0U, current;
    char ch, decoded;

    timer0_init();
    lcd_init();
    morse_parser_init(&parser);
    uart0_init();

    while (1)
    {
        ch = uart0_getchar();
        current = uart0_rx_errors();
        if (current != last_errors)
        {
            /* Fail visibly and resynchronize at the next delimiter. */
            parser.invalid = 1;
            last_errors = current;
        }
        if (morse_parser_feed(&parser, ch, &decoded))
        {
            if (col == 16U)
            {
                col = 0U;
                row ^= 1U;
                if (row == 0U)
                    lcd_cmd(0x01U);
                else
                    lcd_cmd(0xC0U);
            }
            lcd_data((unsigned char)decoded);
            ++col;
        }
    }
}
