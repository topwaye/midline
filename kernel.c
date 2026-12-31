/*
 * kernel.c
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

#include <stdarg.h>
#include <assert.h>

#include "kernel.h"

struct en_word * unlink_word ( struct en_word * p )
{
    struct en_word * t;

    assert ( p );
    t = p -> prior;
    if ( t )
        t -> next = p -> next;
    t = p -> next;
    if ( t )
        t -> prior = p -> prior;

    return p;
}

void link_words ( int len, struct en_word * list, ... )
{
    va_list ap;
    struct en_word * p, * t;

    va_start ( ap, list );

    assert ( len > 0 );
    while ( -- len )
    {
        p = va_arg ( ap, struct en_word * );
        assert ( p );
        assert ( list );
        t = list -> next;
        if ( t )
            t -> prior = p;
        list -> next = p;
        p -> prior = list;
        p -> next = t;
        list = p;
    }

    va_end ( ap );
}

void link_lines ( int len, struct en_word * list, ... )
{
    va_list ap;
    struct en_word * p, * t;

    va_start ( ap, list );

    assert ( len > 0 );
    while ( -- len )
    {
        p = va_arg ( ap, struct en_word * );
        assert ( p );
        assert ( list );
        t = list -> down;
        list -> down = p;
        p -> down = t;
        list = p;
    }

    va_end ( ap );
}

struct en_word * init_word ( struct en_word * p, int neg, struct en_content * sen )
{
    assert ( p );
    p -> negative = neg;
    p -> sen_content = sen;
    p -> prior = NULL;
    p -> next = NULL;
    p -> down = NULL;

    return p;
}

struct en_word * new_word ( struct en_word * p )
{
    return init_word ( p, 0, NULL );
}

struct en_word * new_word_with_negation ( struct en_word * p )
{
    return init_word ( p, 1, NULL );
}

struct en_word * new_null_word ( struct en_word * p, struct en_content * sen )
{
    return init_word ( p, 0, sen );
}

static sentence_observer_t sentence_observer = NULL;

void set_sentence_observer ( sentence_observer_t observer )
{
    sentence_observer = observer;
}

void new_sentence ( struct en_content * sen, struct en_word * segs, struct en_word * start, int outer_start, jump_t jmp_func )
{
    assert ( sen );
    sen -> segments = segs;
    sen -> start = start;
    sen -> outer_start = outer_start;

    if ( sentence_observer )
        sentence_observer ( sen, jmp_func );

    if ( jmp_func )
        jmp_func ( 0, sen );
}
