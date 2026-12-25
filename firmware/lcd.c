#include <lpc214x.h>
#include "lcd.h"

#define LCD_RS        (1U << 16)
#define LCD_EN        (1U << 17)
#define LCD_DATA_MASK (0x0FU << 18)
#define LCD_PIN_MASK  (LCD_RS | LCD_EN | LCD_DATA_MASK)

/* Temporary software delay */
static void lcd_delay_ms(unsigned int ms)
{
    unsigned int i, j;

    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 6000; j++);
    }
}

/* Generate enable pulse */
static void lcd_strobe(void)
{
    IOSET1 = LCD_EN;
    lcd_delay_ms(1);

    IOCLR1 = LCD_EN;
    lcd_delay_ms(1);
}

/* Transmit four data bits */
static void lcd_write_nibble(unsigned char nibble)
{
    IOCLR1 = LCD_DATA_MASK;

    IOSET1 = (nibble & 0x0F) << 18;

    lcd_strobe();
}

/* Send LCD command */
void lcd_cmd(unsigned char cmd)
{
    IOCLR1 = LCD_RS;

    lcd_write_nibble(cmd >> 4);
    lcd_write_nibble(cmd & 0x0F);

    lcd_delay_ms(2);
}

/* Send character data */
void lcd_data(unsigned char data)
{
    IOSET1 = LCD_RS;

    lcd_write_nibble(data >> 4);
    lcd_write_nibble(data & 0x0F);

    lcd_delay_ms(2);
}

/* Initialize LCD */
void lcd_init(void)
{
    IO1DIR |= LCD_PIN_MASK;

    IOCLR1 = LCD_PIN_MASK;

    lcd_delay_ms(20);

    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
}

/* Display string */
void lcd_string(const char *str)
{
    while (*str != '\0')
    {
        lcd_data(*str);
        str++;
    }
}
