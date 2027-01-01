/*
 * dict.c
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

#include "kernel.h"

/* complement-object phrases */

struct en_word word_11 [ ] = { { "play" } };
struct en_word word_12 [ ] = { { "what" }, { "what" } };

struct en_word word_13 [ ] = { { "at" } };
struct en_word word_14 [ ] = { { "home" } };

struct en_word word_15 [ ] = { { "think" } };

struct en_word word_16 [ ] = { { "want" } };

struct en_word word_17 [ ] = { { "playing" } };
struct en_word word_18 [ ] = { { "cards" } };

struct en_word word_19 [ ] = { { "bad" } };

struct en_word word_20 [ ] = { { "in" } };
struct en_word word_21 [ ] = { { "my" }, { "my" } };
struct en_word word_22 [ ] = { { "verse" } };

struct en_word word_23 [ ] = { { "ever" } };
struct en_word word_24 [ ] = { { "live" } };
struct en_word word_25 [ ] = { { "young" } };

struct en_word word_26 [ ] = { { "singing" } };
struct en_word word_27 [ ] = { { "or" } };
struct en_word word_28 [ ] = { { "dancing" } };

struct en_word word_29 [ ] = { { "with" } };
struct en_word word_30 [ ] = { { "who" } };

struct en_word word_31 [ ] = { { "love" } };
struct en_word word_32 [ ] = { { "everything" } };

struct en_word word_33 [ ] = { { "loved" } };

struct en_word word_34 [ ] = { { "give" } };
struct en_word word_35 [ ] = { { "him" } };

struct en_word word_36 [ ] = { { "money" } };

struct en_word word_37 [ ] = { { "to" } };

struct en_word word_38 [ ] = { { "for" } };

struct en_word word_39 [ ] = { { "do" } };
struct en_word word_40 [ ] = { { "that" } };

struct en_word word_41 [ ] = { { "go" } };
struct en_word word_42 [ ] = { { "where" } };

struct en_word word_43 [ ] = { { "as" }, { "as" } };
struct en_word word_44 [ ] = { { "tall" } };

struct en_word word_45 [ ] = { { "work" } };
struct en_word word_46 [ ] = { { "hard" } };

struct en_word word_47 [ ] = { { "gonna" } };

struct en_word word_48 [ ] = { { "going" } };
struct en_word word_49 [ ] = { { "off" } };

struct en_word word_50 [ ] = { { "feel" } };
struct en_word word_51 [ ] = { { "how" } };

struct en_word word_52 [ ] = { { "eat" } };
struct en_word word_53 [ ] = { { "a" } };
struct en_word word_54 [ ] = { { "piece" } };
struct en_word word_55 [ ] = { { "of" } };
struct en_word word_56 [ ] = { { "cake" } };

struct en_word word_57 [ ] = { { "the" } };
struct en_word word_58 [ ] = { { "enemy" }, { "enemy" } };

struct en_word word_59 [ ] = { { "friend" } };

struct en_word word_60 [ ] = { { "often" } };

struct en_word word_61 [ ] = { { "since" } };
struct en_word word_62 [ ] = { { "when" } };

struct en_word word_63 [ ] = { { "have" } };

struct en_word word_64 [ ] = { { "there" } };

struct en_word word_65 [ ] = { { "about" } };

struct en_word word_66 [ ] = { { "plus" } };

struct en_word word_67 [ ] = { { "equals" } };
struct en_word word_68 [ ] = { { "two" } };

struct en_word word_69 [ ] = { { "let" } };

struct en_word word_70 [ ] = { { "look" } };

struct en_word word_71 [ ] = { { "like" } };

struct en_word word_72 [ ] = { { "neither" } };

struct en_word word_73 [ ] = { { "only" } };
struct en_word word_74 [ ] = { { "if" } };

/* break syllables */

struct en_word word_100 [ ] = { { "are", 2 }, { "are", 2 } };
struct en_word word_101 [ ] = { { "is", 2 } };
struct en_word word_102 [ ] = { { "to", 1 }, { "to", 1 } };
struct en_word word_103 [ ] = { { "be", 1 }, { "be", 1 } };

struct en_word word_104 [ ] = { { "do", 2 } };
struct en_word word_105 [ ] = { { "does", 2 } };

struct en_word word_106 [ ] = { { "shall", 5 } };

struct en_word word_107 [ ] = { { "would", 2 } };
struct en_word word_108 [ ] = { { "have", 1 } };
struct en_word word_109 [ ] = { { "been", 1 } };

struct en_word word_110 [ ] = { { "have", 2 } };

struct en_word word_111 [ ] = { { "can", 6 } };

/* subjects */

struct en_word word_b [ ] = { { "you" }, { "you" } };
struct en_word word_c [ ] = { { "he" } };

/* word_null: the only entry point where a sentence is nested */

struct en_word word_null [ ] = { { 0 }, { 0 } };

/* sentences */

struct en_content sentence [ ] = { { 0 }, { 0 } };
