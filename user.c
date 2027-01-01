/*
 * user.c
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
 * case 1 = case 4, indicating case 1 and case 4 have the same meaning.
 * case 2 = case 3, indicating case 2 and case 3 have the same meaning.
 *
 * whether to flip the meaning of a target value by altering a positive or negative correspondence through the negative form of 'be'
 * or 'do' ( i.e, the break syllable version of 'not', which is a negative correspondence ) is a matter for you to judge.
 *
 * both 'be' and 'do' mean 'to correspond' or 'to correspond positively', and their negative forms, which negates only themselves,
 * mean 'not to correspond' or 'to correspond negatively', implying that only if a target value takes the opposite meaning
 * does it correspond.
 *
 * in English, a subject is not an individual subject, but an aggregated subject overlaid with a break syllable, in other words,
 * a subject in English has a state rather than being stateless. an aggregated subject expresses a complete meaning.
 *
 * here are examples of aggregated subjects:
 *
 * 'aren't you' indicates a 'non-corresponding' version of 'you', meaning 'you' does not correspond.
 * 'don't you' indicates a 'non-corresponding' version of 'you', meaning 'you' does not correspond.
 * 'can't you' indicates an 'incapable' version of 'you', meaning 'you' does not have the ability.
 *
 * now let's look at a complete example sentence:
 *
 * 'you aren't red' = 'you aren't' + 'red'
 *
 * the expression above indicates a 'non-corresponding' version of 'you' plus 'red', meaning 'you' and 'red' do not correspond.
 * that is the full original meaning of this sentence, implying 'you' corresponds to 'not red' ( i.e, case 2 = case 3 ), which is
 * equivalent to the expression below:
 *
 * 'you are not red' = 'you are' + 'not red'
 *
 * the result of the expression above is stored in the subject 'you' as the full meaning of the sentence where there is only a subject
 * entity and no object entity.
 *
 * in a sentence where both subject and object entities are present, the result of a subject expression is stored in the subject entity,
 * and the result of an object expression is stored in the object entity. together, they express the full meaning of the sentence.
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

#include <stdio.h>

#include "kernel.h"
#include "render.h"
#include "dict.h"

/*
 * here is the segment structure used by the following functions:
 *
 *        +------------+
 *     +  | breakpoint |
 *        +------------+
 *     C  | complement |
 *        +------------+
 *     O  |   object   |
 *        +------------+
 *
 * note: a segment contains up to 2 groups: group one where complements and breakpoints belong, and group two where objects belong.
 * note: only complements are overlaid with breakpoints.
 */

void add_1 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_13 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_14 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, debug_jump );
    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_2 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_13 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_14 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_2, segment_1 );

    new_sentence ( sentence, subject_1, word_12, 0, debug_jump );
    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_4 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_17 );
    struct en_word * segment_2 = new_word ( word_13 );

    link_words
    (
        5,
        new_word ( word_107 ),                      /* break zone */
        new_word ( word_108 ),                      /* break zone */
        new_word ( word_109 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    segment_1 = word_108;

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_14 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_107 ) ), subject_1 );
    subject_1 = word_107;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_5 ( void )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_13 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_14 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 1, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3 */

    struct en_word * segment_3 = new_word ( word_15 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_3,                                  /* complement zone */
        word_null                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_2 );
    subject_2 = word_104;

    /* forming sentence 2 */

    link_lines ( 2, subject_2, segment_3 );

    new_sentence ( sentence + 1, subject_2, word_12, 0, jump );
}

void add_6 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_13 );

    link_words
    (
        3,
        new_word ( word_100 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_14 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, subject_1, new_word_with_negation ( unlink_word ( word_100 ) ) );

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_7 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word_with_negation ( word_19 );

    link_words
    (
        1,
        segment_1                                   /* complement zone */
    );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void add_8 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_19 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        new_word ( word_103 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    segment_1 = word_103;

    /* adding a subject */

    struct en_word word_0 [ ] = { { "(you)" } };
    struct en_word * subject_1 = word_0;

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_9 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_23 );
    struct en_word * segment_2 = new_word ( word_25 );
    struct en_word * segment_3 = new_word ( word_20 );

    link_words
    (
        3,
        new_word ( word_106 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_24 )                        /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    link_words
    (
        3,
        segment_3,                                  /* complement zone */
        new_word ( word_21 ),                       /* object zone */
        new_word ( word_22 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_21 + 1 );

    link_words ( 3, subject_1, new_word ( word_31 ), new_word_with_negation ( unlink_word ( word_106 ) ) );

    /* forming a sentence */

    link_lines ( 4, subject_1, segment_3, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_10 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_26 );
    struct en_word * segment_2 = new_word ( word_27 );
    struct en_word * segment_3 = new_word ( word_28 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* sentence zone */
    );

    link_words
    (
        2,
        new_word ( word_100 + 1 ),                  /* break zone */
        segment_3                                   /* complement zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_b );
    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 2, new_word ( unlink_word ( word_100 ) ), subject_1 );
    link_words ( 2, new_word ( unlink_word ( word_100 + 1 ) ), subject_2 );
    subject_1 = word_100;
    subject_2 = word_100 + 1;

    /* forming a sentence */

    link_lines ( 5, subject_1, segment_1, segment_2, subject_2, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_11 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_30 );

    link_words
    (
        2,
        new_word ( word_101 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_c );

    link_words ( 2, new_word ( unlink_word ( word_101 ) ), subject_1 );
    subject_1 = word_101;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_30, 0, jump );
}

void add_12 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_19 );

    link_words
    (
        2,
        new_word ( word_101 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_30 );

    link_words ( 2, subject_1, new_word ( unlink_word ( word_101 ) ) );

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_13 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_16 );
    struct en_word * segment_2 = new_word ( word_30 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        3,
        new_word ( word_102 ),                      /* break zone */
        new_word ( word_103 ),                      /* break zone */
        segment_2                                   /* complement zone */
    );

    segment_2 = word_102;

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_30, 0, jump );
}

void add_14 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_16 );
    struct en_word * segment_2 = new_word ( word_31 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        3,
        new_word ( word_102 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        new_word ( word_30 )                        /* object zone */
    );

    segment_2 = word_102;

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_30, 0, jump );
}

void add_with_starting_point ( struct en_word * starting )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_16 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_29 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        new_word ( word_102 ),                      /* break zone */
        segment_2                                   /* complement zone */
    );

    segment_2 = word_102;

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_30 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 4, subject_1, segment_1, segment_2, segment_3 );

    new_sentence ( sentence, subject_1, starting, 0, jump );
}

void add_15 ( void )
{
    add_with_starting_point ( word_30 );
}

void add_16 ( void )
{
    add_with_starting_point ( word_29 );
}

void add_17 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_16 );
    struct en_word * segment_2 = new_word ( word_33 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        3,
        new_word_with_negation ( word_102 ),        /* break zone */
        new_word ( word_103 ),                      /* break zone */
        segment_2                                   /* complement zone */
    );

    segment_2 = word_102;

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, NULL, 0, debug_jump );
    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_18 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_34 );
    struct en_word * segment_2 = new_word ( word_12 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_19 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_34 );
    struct en_word * segment_2 = new_word ( word_37 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_36 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_30 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_30, 0, jump );
}

void add_20 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_30 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, subject_1, new_word ( unlink_word ( word_100 ) ) );

    /* forming sentence 1 */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_30, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 2 */

    struct en_word * segment_2 = word_null;

    link_words
    (
        2,
        new_word ( word_100 + 1 ),                  /* break zone */
        segment_2                                   /* complement zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 2, new_word ( unlink_word ( word_100 + 1 ) ), subject_2 );
    subject_2 = word_100 + 1;

    /* forming sentence 2 */

    link_lines ( 2, subject_2, segment_2 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

void add_21 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_39 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_40 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_40, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 2, 3, 4 */

    struct en_word * segment_2 = new_word ( word_31 );
    struct en_word * segment_3 = new_word ( word_38 );
    struct en_word * segment_4 = word_null;

    link_words
    (
        3,
        new_word ( word_105 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        new_word ( word_32 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_4                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_c );

    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_2 );
    subject_2 = word_105;

    /* forming sentence 2 */

    link_lines ( 4, subject_2, segment_2, segment_3, segment_4 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, debug_jump );
    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

void add_22 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_39 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_40 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_40, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 2, 3, 4 */

    struct en_word * segment_2 = new_word ( word_31 );
    struct en_word * segment_3 = new_word ( word_38 );
    struct en_word * segment_4 = word_null;

    link_words
    (
        3,
        new_word ( word_105 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        new_word ( word_32 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_4                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_c );

    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_2 );
    subject_2 = word_105;

    /* forming sentence 2 */

    link_lines ( 4, subject_2, segment_2, segment_4, segment_3 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, debug_jump );
    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

//void add_22 ( void )
//{
//    /* forming complement-object segment 1 */
//
//    struct en_word * segment_1 = new_word ( word_39 );
//
//    link_words
//    (
//        2,
//        segment_1,                                  /* complement zone */
//        new_word ( word_40 )                        /* object zone */
//    );
//
//    /* adding subject 1 */
//
//    struct en_word * subject_1 = new_word ( word_b );
//
//    link_words ( 1, subject_1 );
//
//    /* forming sentence 1 */
//
//    link_lines ( 2, subject_1, segment_1 );
//
//    new_sentence ( sentence, subject_1, word_40, 0, NULL );
//
//    /* filling word_null */
//
//    new_null_word ( word_null, sentence );
//
//    /* forming complement-object segment 2, 3 */
//
//    struct en_word * segment_2 = new_word ( word_31 );
//    struct en_word * segment_3 = new_word ( word_38 );
//
//    link_words
//    (
//        4,
//        new_word ( word_105 ),                      /* break zone */
//        segment_2,                                  /* complement zone */
//        new_word ( word_32 ),                       /* object zone */
//        word_null
//    );
//
//    link_words
//    (
//        2,
//        segment_3,                                  /* complement zone */
//        new_word ( word_35 )                        /* object zone */
//    );
//
//    /* adding subject 2 */
//
//    struct en_word * subject_2 = new_word ( word_c );
//
//    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_2 );
//    subject_2 = word_105;
//
//    /* forming sentence 2 */
//
//    link_lines ( 3, subject_2, segment_2, segment_3 );
//
//    new_sentence ( sentence + 1, subject_2, NULL, 0, debug_jump );
//    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
//}

void add_23 ( void )
{
    /* forming complement-object segment 1, 3 */

    struct en_word * segment_1 = new_word ( word_39 );
    struct en_word * segment_3 = new_word ( word_38 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_32 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 3, subject_1, segment_1, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 2, 4 */

    struct en_word * segment_2 = new_word ( word_31 );
    struct en_word * segment_4 = word_null;

    link_words
    (
        3,
        new_word ( word_105 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        new_word ( word_40 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_4                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_c );

    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_2 );
    subject_2 = word_105;

    /* forming sentence 2 */

    link_lines ( 3, subject_2, segment_2, segment_4 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, debug_jump );
    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

void add_24 ( void )
{
    /* forming complement-object segment 1, 3 */

    struct en_word * segment_1 = new_word ( word_39 );
    struct en_word * segment_3 = new_word ( word_38 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 3, subject_1, segment_1, segment_3 );

    new_sentence ( sentence, subject_1, word_12, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 2 */

    struct en_word * segment_2 = new_word ( word_31 );

    link_words
    (
        3,
        new_word ( word_105 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        word_null                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_c );

    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_2 );
    subject_2 = word_105;

    /* forming sentence 2 */

    link_lines ( 2, subject_2, segment_2 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, debug_jump );
    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

void add_25 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_102 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_41 ),                       /* complement zone */
        new_word ( word_42 )                        /* object zone */
    );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_42, 0, jump );
}

void add_26 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_41 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_42 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_42, 0, jump );
}

void add_27 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_42 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_42, 0, jump );
}

void add_28 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_42 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_42, 0, jump );
}

void add_29 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_43 );
    struct en_word * segment_3 = new_word ( word_43 + 1 );

    link_words
    (
        3,
        new_word ( word_100 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_44 )                        /* complement zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_30 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_43 );
    struct en_word * segment_2 = new_word ( word_43 + 1 );

    link_words
    (
        3,
        new_word ( word_100 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_44 )                        /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* sentence zone */
    );

    struct en_word word_0 [ ] = { { "(tall)" } };
    struct en_word * segment_3 = word_0;

    link_words
    (
        2,
        new_word ( word_101 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_b );
    struct en_word * subject_2 = new_word ( word_c );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    link_words ( 2, subject_2, new_word ( unlink_word ( word_101 ) ) );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 5, subject_1, segment_1, segment_2, subject_2, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_31 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_45 );
    struct en_word * segment_4 = new_word ( word_43 );
    struct en_word * segment_2 = new_word ( word_43 + 1 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_4,                                  /* complement zone */
        new_word ( word_46 )                        /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* sentence zone */
    );

    struct en_word word_0 [ ] = { { "(work)" }, { "(hard)" } };
    struct en_word * segment_3 = word_0;
    struct en_word * segment_5 = word_0 + 1;

    link_words
    (
        2,
        new_word ( word_111 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_5                                   /* complement zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_b );
    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    link_words ( 2, subject_2, new_word ( unlink_word ( word_111 ) ) );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 7, subject_1, segment_1, segment_4, segment_2, subject_2, segment_3, segment_5 );

    new_sentence ( sentence, subject_1, NULL, 0, debug_jump );
    new_sentence ( sentence, subject_1, NULL, 0, jump );
}
