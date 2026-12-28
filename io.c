/*
 * io.c
 *
 * Copyright (C) 1976.12.27 TOP WAYE topwaye@hotmail.com
 *
 * basic human brain language logic shown by a recursive algorithm running on a basic CPU architecture.
 * give a few words to the algorithm, and it gives you an English sentence. this algorithm is called Midline.
 *
 * for a language, being clearly spoken and clearly heard is the top priority. that is why it is necessary to change the pronunciation
 * of certain words by adding break syllables. for example, 'play' is changed to 'to play', and 'be' is changed to 'to be', that is,
 * add a break syllable as a breakpoint to make the target word sound clearer in the middle of multiple words. another example,
 * 'do' is SUPERFICIALLY overlaid onto a subject to change pronunciation, helping to clearly locate the subject in a sentence.
 *
 * 'not' is a judgment concept in logic. it's a matter of 'true' or 'false'. for example, 'not him' means he is false, that is,
 * he is negated. ( placed in a context of choice, it means a negative choice against him. )
 *
 * 'do' is a predicate that has degenerated into a break syllable. 'don't' is the negation of 'do', which means 'do' is false.
 * ( which means the opposite of 'do' is true. for example, if 'red' is false, then the opposite, 'not red', is true. )
 *
 * negation flips a value by marking the value as false with a negation marker to turn the value into its opposite meaning.
 *
 * both 'do' and 'be' mean 'to connect', which can be extended to mean 'to conduct', like connecting one puddle of water to another.
 * their negative forms mean 'not to connect', which can be extended to mean 'not to conduct'. in other words, 'do' and 'be' refer to
 * connectivity or conductivity. that is why we say English is a language made of water!
 *
 * note: even if one puddle of water is not connected to another puddle, they are still related, not unrelated. in other words,
 *       they are negatively related, which means a puddle can be connected to other puddles, just not to this particular one.
 * note: the negatives of 'do' and 'be' only negate themselves, while 'will', 'have', and 'can' have their own meanings, and their
 *       negative forms only negate themselves as well.
 * note: in English, there are only 2 predicates, 'do' and 'be', which have already degenerated into break syllables, so we no longer
 *       use the predicate concept. instead, we use the complement concept.
 * note: a passive sentence is when the subject's role changes from the doer of an action to the receiver of the action.
 *
 * in ancient times, there were no subjects, only complement-object phrases. in modern times, when constructing a sentence, we need
 * to add a subject to these complement-object phrases.
 *
 * the language formula for English is as follows:
 *
 *            S
 *     +      +                  +          +S |
 *     C  =>  C  =>  S+C(O)  =>  SC(O)  =>   C | O
 *     O      O
 *
 * the language formula extension for English is as follows:
 *
 *            S
 *     +      +
 *     +      +        +          +
 *     +      +        +         ++          +S |
 *     C  =>  C  =>  S+C(O)  =>  SC(O)  =>  ++C | O
 *     O      O
 *
 *  +: a break syllable, like 'do' or 'be', INVISIBLE in our brains.
 *  S: a subject.
 *  C: a complement, which can be a verb, preposition, adjective, or noun, overlaid with break syllables.
 *  O: an object.
 *
 * here are example sentences applying the above formula:
 *
 * 1. who are you ?
 *
 *             +you |
 *              who |
 *
 * 2. what do you think you play ?
 *
 *             +you |
 *            think |
 *              you |
 *             play | what
 *
 * 3. don't you want me to play with him ?
 *
 *             -you |
 *             want | me
 *            +play |
 *             with | him
 *
 * 4. my love shall in my verse ever live young.
 *
 *         +my love |
 *               in | my verse
 *        ever live |
 *            young |
 *
 * 5. would you have been playing cards ?
 *
 *             +you |
 *        ++playing | cards
 *
 * 6. don't be bad.
 *
 *           -[you] |
 *             +bad |
 *
 * as can be seen above, in English logic, there are only 3 elements, SCO, divided by a single midline. when the primary break syllable
 * 'do' or the secondary break syllable '-ing' is present, the elements are spread on both sides of the midline. when the primary break
 * syllable 'be' is present, the elements are distributed on just one side.
 *
 * know that all the thinking in our brains is just mathematical permutations and combinations.
 *
 * https://github.com/topwaye/midline
 */

#include <stdio.h>
#include <stdarg.h>

#include "io.h"

#define PRINT_BUFFER_SIZE       32          /* must be greater than 1 */

char print_buffer [ PRINT_BUFFER_SIZE ] = { 0 };

int print_position = 0;
static print_sink_t print_sink = NULL;

void set_print_sink ( print_sink_t sink )
{
    print_sink = sink;
}

void print_buffer_flush ( void )
{
    print_buffer [ print_position ] = '\0';
    print_position = 0;

    if ( print_sink )
        print_sink ( print_buffer );
    else
        printf ( "%s", print_buffer );
}

void print_buffer_putchar ( char c )
{
    if ( print_position + 1 == PRINT_BUFFER_SIZE )
        print_buffer_flush ( );

    print_buffer [ print_position ++ ] = c;
}

/* simple replacement for C's print supporting only %s and %% */

int print ( const char * fmt, ... )
{
    va_list ap;
    int n;
    const char * p;

    if ( ! fmt )
        return 0;

    va_start ( ap, fmt );

    n = 0;
    p = fmt;
    while ( * p )
    {
        if ( * p == '%' )
        {
            p ++;
            if ( * p == '%' )
            {
                print_buffer_putchar ( '%' );
                n ++;
                p ++;
            }
            else if ( * p == 's' )
            {
                const char * s = va_arg ( ap, const char * );
                if ( ! s )
                    s = "(null)";
                while ( * s )
                {
                    print_buffer_putchar ( * s );
                    n ++;
                    s ++;
                }
                p ++;
            }
            else
            {
                /* unsupported specifier: print percent and the specifier literally */

                print_buffer_putchar ( '%' );
                n ++;
                if ( * p )
                {
                    print_buffer_putchar ( * p );
                    n ++;
                    p ++;
                }
            }
        }
        else
        {
            print_buffer_putchar ( * p );
            n ++;
            p ++;
        }
    }

    va_end ( ap );

    return n;
}
