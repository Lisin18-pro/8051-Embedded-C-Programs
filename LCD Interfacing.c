#include <reg51.h>

#define lcd P1

sbit rs = P2^0;
sbit rw = P2^1;
sbit e  = P2^2;

void delay(unsigned int);
void cmd(unsigned char);
void ldata(unsigned char);

char msg1[] = "INTERFACING LCD";
char msg2[] = "WITH 8051";

void delay(unsigned int d)
{
    unsigned int i;

    for(; d > 0; d--)
    {
        for(i = 250; i > 0; i--);
    }
}

void cmd(unsigned char c)
{
    lcd = c;

    rs = 0;
    rw = 0;
    e  = 1;

    delay(1);

    e = 0;

    delay(5);
}

void ldata(unsigned char c)
{
    lcd = c;

    rs = 1;
    rw = 0;
    e  = 1;

    delay(1);

    e = 0;

    delay(5);
}

void main()
{
    unsigned char i;

    cmd(0x38);      // 8-bit mode, 2 lines
    cmd(0x0C);      // Display ON, Cursor OFF
    cmd(0x06);      // Auto increment cursor
    cmd(0x01);      // Clear display

    cmd(0x80);      // First line

    for(i = 0; msg1[i] != '\0'; i++)
    {
        ldata(msg1[i]);
    }

    cmd(0xC0);      // Second line

    for(i = 0; msg2[i] != '\0'; i++)
    {
        ldata(msg2[i]);
    }

    while(1);
}
