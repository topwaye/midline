/*
 * usr2.c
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

void add_32 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_47 );
    struct en_word * segment_2 = new_word ( word_11 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_33 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_47 );
    struct en_word * segment_2 = new_word ( word_12 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        new_word ( word_103 ),                      /* break zone */
        segment_2                                   /* complement zone */
    );

    segment_2 = word_103;

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_34 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_48 );
    struct en_word * segment_2 = new_word ( word_11 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        3,
        new_word ( word_102 ),                      /* break zone */
        segment_2,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    segment_2 = word_102;

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_35 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_48 );
    struct en_word * segment_2 = new_word ( word_12 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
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

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_36 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_48 );

    link_words
    (
        3,
        new_word ( word_100 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_42 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_42, 0, jump );
}

void add_37 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_41 );
    struct en_word * segment_2 = new_word ( word_49 );

    link_words
    (
        1,
        segment_1                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_49, 0, jump );
}

void add_38 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_50 );
    struct en_word * segment_2 = new_word ( word_51 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_51, 0, jump );
}

void add_39 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_51 );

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

    new_sentence ( sentence, subject_1, word_51, 0, jump );
}

void add_40 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_52 );

    link_words
    (
        6,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_53 ),                       /* object zone */
        new_word ( word_54 ),                       /* object zone */
        new_word ( word_55 ),                       /* object zone */
        new_word ( word_56 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_41 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_53 );

    link_words
    (
        3,
        new_word ( word_101 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_59 )                        /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_57 );

    link_words ( 6, new_word ( unlink_word ( word_101 ) ), subject_1, new_word ( word_58 ), new_word ( word_55 ),
                 new_word ( word_21 ), new_word ( word_58 + 1 ) );
    subject_1 = word_101;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_42 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_60 );

    link_words
    (
        4,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_11 ),                       /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_43 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_60 );

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word_with_negation ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_44 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_17 );
    struct en_word * segment_2 = new_word ( word_61 );

    link_words
    (
        4,
        new_word ( word_110 ),                      /* break zone */
        new_word ( word_109 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    segment_1 = word_109;

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_62 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_110 ) ), subject_1 );
    subject_1 = word_110;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_61, 0, jump );
}

void add_with_starting_point_2 ( struct en_word * starting )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_17 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* forming sentence 1 */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4, 5 */

    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word_with_negation ( word_19 );
    struct en_word * segment_5 = word_null;

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_4                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_5                                   /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_1 );
    subject_1 = word_104;

    /* forming sentence 2 */

    link_lines ( 4, subject_1, segment_3, segment_4, segment_5 );

    new_sentence ( sentence + 1, subject_1, starting, 0, jump );
}

void add_45 ( void )
{
    add_with_starting_point_2 ( NULL );
}

void add_46 ( void )
{
    add_with_starting_point_2 ( word_null );
}

void add_47 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_45 );
    struct en_word * segment_2 = new_word ( word_51 );

    link_words
    (
        1,
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_46 )                        /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_51, 0, jump );
}

void add_48 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_63 );

    link_words
    (
        4,
        segment_1,                                  /* complement zone */
        new_word ( word_12 ),                       /* object zone */
        new_word ( word_53 ),                       /* object zone */
        new_word ( word_59 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_49 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_102 );

    link_words
    (
        5,
        segment_1,                                  /* break zone */
        new_word ( word_103 ),                      /* break zone */
        new_word ( word_27 ),                       /* break zone */
        new_word_with_negation ( word_102 + 1 ),    /* break zone */
        new_word ( word_103 + 1 )                   /* break zone */
    );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void add_with_starting_point_3 ( struct en_word * starting )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_64 );

    link_words
    (
        2,
        new_word ( word_101 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_c );

    link_words ( 2, subject_1, new_word ( unlink_word ( word_101 ) ) );

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, starting, 0, jump );
}

void add_50 ( void )
{
    add_with_starting_point_3 ( NULL );
}

void add_51 ( void )
{
    add_with_starting_point_3 ( word_64 );
}

void add_52 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_65 );
    struct en_word * segment_2 = new_word ( word_41 );
    struct en_word * segment_3 = new_word ( word_49 );

    link_words
    (
        2,
        new_word ( word_100 ),                      /* break zone */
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
        1,
        segment_3                                   /* complement zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 2, new_word ( unlink_word ( word_100 ) ), subject_1 );
    subject_1 = word_100;

    /* forming a sentence */

    link_lines ( 4, subject_1, segment_1, segment_2, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_53 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_67 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_68 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 3, subject_1, new_word ( word_66 ), new_word ( word_35 ) );

    /* forming a sentence */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_54 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_11 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 2, subject_1, segment_1 );

    new_sentence ( sentence, subject_1, word_12, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3 */

    struct en_word * segment_3 = new_word_with_negation ( word_19 );

    link_words
    (
        2,
        new_word ( word_101 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = word_null;

    link_words ( 2, subject_2, new_word ( unlink_word ( word_101 ) ) );

    /* forming sentence 2 */

    link_lines ( 2, subject_2, segment_3 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}

void add_55 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_69 );
    struct en_word * segment_2 = new_word ( word_11 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void add_56 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_70 );
    struct en_word * segment_2 = new_word ( word_71 );

    link_words
    (
        2,
        new_word ( word_105 ),                      /* break zone */
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* adding a subject */

    struct en_word * subject_1 = new_word ( word_12 + 1 );

    link_words ( 2, new_word ( unlink_word ( word_105 ) ), subject_1 );
    subject_1 = word_105;

    /* forming a sentence */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_12, 0, jump );
}

void add_57 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_72 );

    link_words
    (
        3,
        new_word ( word_105 ),                      /* break zone */
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* sentence zone */
    );

    struct en_word word_0 [ ] = { { "(play)" }, { "(cards)" } };
    struct en_word * segment_3 = word_0;

    link_words
    (
        3,
        new_word ( word_104 ),                      /* break zone */
        segment_3,                                  /* complement zone */
        word_0 + 1                                  /* object zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_c );
    struct en_word * subject_2 = new_word ( word_b );

    link_words ( 2, subject_1, new_word_with_negation ( unlink_word ( word_105 ) ) );
    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_2 );
    subject_2 = word_104;

    /* forming a sentence */

    link_lines ( 5, subject_1, segment_1, segment_2, subject_2, segment_3 );

    new_sentence ( sentence, subject_1, NULL, 0, jump );
}

void add_58 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_73 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word_with_negation ( word_19 );

    link_words
    (
        2,
        segment_1,                                  /* sentence zone */
        new_word ( word_74 )                        /* sentence zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_4                                   /* complement zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_b );
    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 1, subject_1 );
    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_2 );
    subject_2 = word_104;

    /* forming a sentence */

    link_lines ( 6, segment_1, subject_1, segment_2, subject_2, segment_3, segment_4 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void add_59 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_73 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word_with_negation ( word_19 );

    link_words
    (
        2,
        segment_1,                                  /* sentence zone */
        new_word ( word_74 )                        /* sentence zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_4                                   /* complement zone */
    );

    /* adding subjects */

    struct en_word * subject_1 = new_word ( word_b );
    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 1, subject_1 );
    link_words ( 1, subject_2 );

    /* forming a sentence */

    link_lines ( 6, subject_2, segment_3, segment_4, segment_1, subject_1, segment_2 );

    new_sentence ( sentence, subject_2, NULL, 0, jump );
}

void add_60 ( void )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4, 5 */

    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word_with_negation ( word_19 );
    struct en_word * segment_5 = new_word ( word_73 );

    link_words
    (
        2,
        new_word ( word_104 ),                      /* break zone */
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_4                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_5,                                  /* object zone */
        word_null                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 2, new_word ( unlink_word ( word_104 ) ), subject_2 );
    subject_2 = word_104;

    /* forming sentence 2 */

    link_lines ( 4, subject_2, segment_3, segment_4, segment_5 );

    new_sentence ( sentence + 1, subject_2, word_73, 0, jump );
}

void add_61 ( void )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* adding subject 1 */

    struct en_word * subject_1 = new_word ( word_b );

    link_words ( 1, subject_1 );

    /* forming sentence 1 */

    link_lines ( 3, subject_1, segment_1, segment_2 );

    new_sentence ( sentence, subject_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4, 5 */

    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word_with_negation ( word_19 );
    struct en_word * segment_5 = new_word ( word_73 );

    link_words
    (
        1,
        segment_3                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_4                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_5,                                  /* object zone */
        word_null                                   /* object zone */
    );

    /* adding subject 2 */

    struct en_word * subject_2 = new_word ( word_b + 1 );

    link_words ( 1, subject_2 );

    /* forming sentence 2 */

    link_lines ( 4, subject_2, segment_3, segment_4, segment_5 );

    new_sentence ( sentence + 1, subject_2, NULL, 0, jump );
}
