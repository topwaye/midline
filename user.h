/*
 * user.h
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

#ifndef USER_H
#define USER_H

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

extern void add_1 ( void );
extern void add_2 ( void );
extern void add_4 ( void );
extern void add_5 ( void );

extern void add_6 ( void );
extern void add_7 ( void );
extern void add_8 ( void );
extern void add_9 ( void );
extern void add_10 ( void );

extern void add_11 ( void );
extern void add_12 ( void );
extern void add_13 ( void );
extern void add_14 ( void );
extern void add_15 ( void );

extern void add_16 ( void );
extern void add_17 ( void );
extern void add_18 ( void );
extern void add_19 ( void );
extern void add_20 ( void );

extern void add_21 ( void );
extern void add_22 ( void );
extern void add_23 ( void );
extern void add_24 ( void );
extern void add_25 ( void );

extern void add_26 ( void );
extern void add_27 ( void );
extern void add_28 ( void );
extern void add_29 ( void );
extern void add_30 ( void );

extern void add_31 ( void );
extern void add_32 ( void );
extern void add_33 ( void );
extern void add_34 ( void );
extern void add_35 ( void );

extern void add_36 ( void );
extern void add_37 ( void );
extern void add_38 ( void );
extern void add_39 ( void );
extern void add_40 ( void );

extern void add_41 ( void );
extern void add_42 ( void );
extern void add_43 ( void );
extern void add_44 ( void );
extern void add_45 ( void );

extern void add_46 ( void );
extern void add_47 ( void );
extern void add_48 ( void );
extern void add_49 ( void );
extern void add_50 ( void );

extern void add_51 ( void );
extern void add_52 ( void );
extern void add_53 ( void );
extern void add_54 ( void );
extern void add_55 ( void );

extern void add_56 ( void );
extern void add_57 ( void );
extern void add_58 ( void );
extern void add_59 ( void );
extern void add_60 ( void );

extern void add_61 ( void );
extern void add_62 ( void );
extern void add_63 ( void );

#endif
