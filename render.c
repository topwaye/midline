/*
 * render.c
 *
 * Copyright (C) 1976.12.27 TOP WAYE topwaye@hotmail.com
 *
 * basic human brain language logic shown by a recursive algorithm running on a basic CPU architecture.
 * give a few words to the algorithm, and it gives you an English sentence. this algorithm is called Midline.
 *
 * for a language, being clearly spoken and clearly heard is the top priority. that is why it is necessary to change the pronunciation
 * of certain words by adding break syllables. for example, 'play' is changed to 'to play', and 'be' is changed to 'to be', that is,
 * add a break syllable as a breakpoint to make the target word sound clearer in the middle of multiple words. another example,
 * 'do' is superficially overlaid onto a subject to change pronunciation, helping to clearly locate the subject in a sentence.
 *
 * 'not' is a judgment concept. it's a matter of 'true' or 'false'. for example, 'not him' means he is false, that is, he is negated.
 *
 * negation turns a value into its opposite meaning by marking the value as false with a negation mark. for example, if 'red' is false,
 * then the opposite, 'not red', is true.
 *
 * 'be' unconditionally establishes a one-to-one correspondence between 2 values, either a positive correspondence or a negative one.
 * 'do' unconditionally establishes a one-to-one correspondence between 2 values, either a positive correspondence or a negative one.
 *
 * a one-to-one correspondence involves an interaction among three values: a subject value, a correspondence value, and a target value.
 * the possible values for each of the three in different cases are as follows:
 *
 *                 subject         correspondence  target
 * case 1:         true            true            true
 * case 2:         true            false           true
 * case 3:         true            true            false
 * case 4:         true            false           false
 *
 * case 1 is equivalent to case 4, i.e, case 1 and case 4 have the same meaning.
 * case 2 is equivalent to case 3, i.e, case 2 and case 3 have the same meaning.
 *
 * whether to flip the meaning of a target value by altering a positive or negative correspondence through the negative form of 'be'
 * or 'do' ( i.e, the break syllable version of 'not', which is a negative correspondence ) is a matter for you to judge.
 *
 * both 'be' and 'do' mean 'to correspond' or 'to correspond positively', and their negative forms, which negates only themselves,
 * mean 'not to correspond' or 'to correspond negatively', implying that only if a target value takes the opposite meaning
 * does it correspond. for example, 'you aren't red' is equivalent to 'you are not red', meaning 'you' and 'red' do not correspond,
 * which implies 'you' corresponds to 'not red'. furthermore, 'aren't you' means 'you' does not correspond!
 *
 * note: in English, there are only 2 predicates, 'be' and 'do', which have already degenerated into break syllables, so we no longer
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
 * note: the formulas above are like the structure of an ozone molecule, where one oxygen atom S is bonded to another oxygen atom C
 *       with a molecular bond, and the third oxygen atom O is relatively free.
 *
 * here are example sentences applying the formulas above:
 *
 * 1. who are you?
 *
 *             +you |
 *              who |
 *
 * 2. what do you think you play?
 *
 *             +you |
 *            think |
 *              you |
 *             play | what
 *
 * 3. don't you want me to play with him?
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
 * 5. would you have been playing cards?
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
 * know that the positive and negative in language logic are symmetrical.
 * know that all the thinking in our brains is just mathematical permutations and combinations.
 *
 * https://github.com/topwaye/midline
 */

#include <assert.h>

#include "kernel.h"
#include "io.h"

const char * FMT_NEWLINE            = "\n";
const char * FMT_STR_SPACE          = "%s ";
const char * FMT_STR_NT             = "%sn't ";
const char * FMT_AI_NT              = "ain't ";
const char * FMT_WO_NT              = "won't ";
const char * FMT_SHA_NT             = "shan't ";
const char * FMT_CA_NT              = "can't ";
const char * FMT_NOT_S              = "not %s ";
const char * FMT_NOT                = "not ";

const char * DBG_FMT_STR_NEG        = "\"--%s\"\n";
const char * DBG_FMT_STR            = "\"%s\"\n";
const char * DBG_FMT_FRAME_BEGIN    = "{\n";
const char * DBG_FMT_FRAME_END      = "}\n";
const char * DBG_FMT_INDENT         = "        ";

void print_content ( struct en_word * t )
{
    assert ( t );
    if ( * t -> content )
    {
        if ( t -> negative )
            switch ( t -> breakpoint )
            {
                case 2 : print ( FMT_STR_NT, t -> content ); break;
                case 3 : print ( FMT_AI_NT ); break;
                case 4 : print ( FMT_WO_NT ); break;
                case 5 : print ( FMT_SHA_NT ); break;
                case 6 : print ( FMT_CA_NT ); break;
                default : print ( FMT_NOT_S, t -> content );
            }
        else
            print ( FMT_STR_SPACE, t -> content );
    }
    else
    {
        if ( t -> negative )
            print ( FMT_NOT );
    }
}

void print_node ( struct en_word * t )
{
    assert ( t );
    print ( t -> negative ? DBG_FMT_STR_NEG : DBG_FMT_STR, t -> content );
}

void print_indent ( int depth )
{
    int i;

    for ( i = 0; i < depth; i ++ )
        print ( DBG_FMT_INDENT );
}

void print_newline ( int newline )
{
    if ( newline )
        print ( FMT_NEWLINE );

    print_buffer_flush ( );
}

void debug_render_frame ( int depth, int eof )
{
    print_indent ( depth );
    print ( eof ? DBG_FMT_FRAME_END : DBG_FMT_FRAME_BEGIN );
}

void debug_render ( int depth, struct en_word * t )
{
    print_indent ( depth );
    t ? print_node ( t ) : print_newline ( 0 );
}

void render ( struct en_word * t )
{
    t ? print_content ( t ) : print_newline ( 1 );
}

void debug_jump ( int depth, struct en_content * sen )
{
    struct en_word * p, * t;

    if ( sen )
    {
        p = sen -> segments;
        while ( p )
        {
            t = p;
            debug_render_frame ( depth, 0 );
            do
            {
                debug_render ( depth + 1, t );
                debug_jump ( depth + 1, t -> sen_content );
                t = t -> next;
            } while ( t );
            debug_render_frame ( depth, 1 );
            p = p -> down;
        }
    }

    if ( ! depth )
        debug_render ( depth, NULL );
}

void jump ( int depth, struct en_content * sen )
{
    struct en_word * p, * q, * t;

    if ( sen )
    {
        p = sen -> segments;
        if ( p )
        {
            q = sen -> start;
            if ( q )
            {
                if ( ! sen -> outer_start )
                {
                    t = q;
                    do
                    {
                        render ( t );
                        jump ( depth + 1, t -> sen_content );
                        t = t -> next;
                    } while ( t );
                }
            }

            do
            {
                t = p;
                do
                {
                    if ( t == q )
                        break;
                    render ( t );
                    jump ( depth + 1, t -> sen_content );
                    t = t -> next;
                } while ( t );
                p = p -> down;
            } while ( p );
        }
    }

    if ( ! depth )
        render ( NULL );
}
