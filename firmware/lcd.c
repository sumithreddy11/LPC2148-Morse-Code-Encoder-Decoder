#include <lpc214x.h>
#include "lcd.h"
#include "timer.h"

#define LCD_RS        (1U << 16)
#define LCD_EN        (1U << 17)
#define LCD_DATA_MASK (0x0FU << 18)
#define LCD_PIN_MASK  (LCD_RS | LCD_EN | LCD_DATA_MASK)

static void lcd_write_nibble(unsigned char nibble)
{
    IOCLR1 = LCD_DATA_MASK;
    IOSET1 = ((unsigned int)nibble & 0x0FU) << 18;
    timer0_delay_us(1U);
    IOSET1 = LCD_EN;
    timer0_delay_us(2U);
    IOCLR1 = LCD_EN;
    timer0_delay_us(2U);
}

static void lcd_write_byte(unsigned char value)
{
    lcd_write_nibble(value >> 4);
    lcd_write_nibble(value & 0x0FU);
    timer0_delay_us(50U);
}

void lcd_cmd(unsigned char cmd)
{
    IOCLR1 = LCD_RS;
    lcd_write_byte(cmd);
    if (cmd == 0x01U || cmd == 0x02U)
        timer0_delay_ms(2U);
}

void lcd_data(unsigned char data)
{
    IOSET1 = LCD_RS;
    lcd_write_byte(data);
}

void lcd_init(void)
{
    IO1DIR |= LCD_PIN_MASK;
    IOCLR1 = LCD_PIN_MASK;
    timer0_delay_ms(40U);
    /* Force 8-bit reset sequence, then switch to 4-bit mode. */
    lcd_write_nibble(0x03U);
    timer0_delay_ms(5U);
    lcd_write_nibble(0x03U);
    timer0_delay_us(150U);
    lcd_write_nibble(0x03U);
    timer0_delay_us(150U);
    lcd_write_nibble(0x02U);
    timer0_delay_us(150U);
    lcd_cmd(0x28U);
    lcd_cmd(0x0CU);
    lcd_cmd(0x06U);
    lcd_cmd(0x01U);
}

void lcd_string(const char *str)
{
    while (*str != '\0')
        lcd_data((unsigned char)*str++);
}
