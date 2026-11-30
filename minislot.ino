/*
 * MINISLOT.c
 *
 * Created: 27-07-2026 22:51:42
 * Author : User
 */

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

uint8_t reel1 = 0;
uint8_t reel2 = 0;
uint8_t reel3 = 0;

/* Clear Reel 1 */
void clearReel1()
{
    PORTD &= ~((1 << PD0) | (1 << PD1) | (1 << PD2));
}

/* Clear Reel 2 */
void clearReel2()
{
    PORTD &= ~((1 << PD3) | (1 << PD4) | (1 << PD5));
}

/* Clear Reel 3 */
void clearReel3()
{
    PORTD &= ~((1 << PD6) | (1 << PD7));
    PORTB &= ~(1 << PB0);
}

/* Show Reel 1 */
void showReel1(uint8_t p)
{
    clearReel1();

    if (p == 0)
        PORTD |= (1 << PD0);

    if (p == 1)
        PORTD |= (1 << PD1);

    if (p == 2)
        PORTD |= (1 << PD2);
}

/* Show Reel 2 */
void showReel2(uint8_t p)
{
    clearReel2();

    if (p == 0)
        PORTD |= (1 << PD3);

    if (p == 1)
        PORTD |= (1 << PD4);

    if (p == 2)
        PORTD |= (1 << PD5);
}

/* Show Reel 3 */
void showReel3(uint8_t p)
{
    clearReel3();

    if (p == 0)
        PORTD |= (1 << PD6);

    if (p == 1)
        PORTD |= (1 << PD7);

    if (p == 2)
        PORTB |= (1 << PB0);
}

int main(void)
{
    /* LED outputs */
    DDRD = 0xFF;

    /* PB0 = Reel 3 LED
       PB4 = Buzzer */
    DDRB |= (1 << PB0) | (1 << PB4);

    /* PB1, PB2, PB3 = buttons */
    DDRB &= ~((1 << PB1) | (1 << PB2) | (1 << PB3));

    /* Pull-ups OFF */
    PORTB &= ~((1 << PB1) | (1 << PB2) | (1 << PB3));

    /* Buzzer OFF initially */
    PORTB &= ~(1 << PB4);

    /* Test buzzer for 3 seconds */
    PORTB |= (1 << PB4);
    _delay_ms(3000);
    PORTB &= ~(1 << PB4);

    while (1)
    {
        /* -------- REEL 1 -------- */

        while (1)
        {
            showReel1(reel1);

            _delay_ms(200);

            reel1++;

            if (reel1 > 2)
                reel1 = 0;

            if (PINB & (1 << PB1))
            {
                _delay_ms(30);

                while (PINB & (1 << PB1))
                {
                }

                break;
            }
        }

        /* -------- REEL 2 -------- */

        while (1)
        {
            showReel2(reel2);

            _delay_ms(200);

            reel2++;

            if (reel2 > 2)
                reel2 = 0;

            if (PINB & (1 << PB2))
            {
                _delay_ms(30);

                while (PINB & (1 << PB2))
                {
                }

                break;
            }
        }

        /* -------- REEL 3 -------- */

        while (1)
        {
            showReel3(reel3);

            _delay_ms(200);

            reel3++;

            if (reel3 > 2)
                reel3 = 0;

            if (PINB & (1 << PB3))
            {
                _delay_ms(30);

                while (PINB & (1 << PB3))
                {
                }

                break;
            }
        }

        /* -------- WIN CONDITION -------- */

        if (reel1 == reel2 && reel2 == reel3)
        {
            PORTB |= (1 << PB4);

            _delay_ms(1000);

            PORTB &= ~(1 << PB4);
        }

        /* Wait before restarting */
        _delay_ms(2000);

        /* Clear all LEDs */
        clearReel1();
        clearReel2();
        clearReel3();

        /* Reset reels */
        reel1 = 0;
        reel2 = 0;
        reel3 = 0;
    }
}
