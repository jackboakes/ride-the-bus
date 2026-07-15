#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;
typedef int8_t S8;
typedef int16_t S16;
typedef int32_t S32;
typedef int64_t S64;
typedef S8 B8;
typedef S16 B16;
typedef S32 B32;
typedef S64 B64;
typedef float F32;
typedef double F64;

typedef enum Suit
{
    Suit_None,
    Suit_Clubs,
    Suit_Diamonds,
    Suit_Hearts,
    Suit_Spades,
    Suit_Count
} Suit;

typedef enum Rank
{
    Rank_None,
    Rank_Ace,
    Rank_Two,
    Rank_Three,
    Rank_Four,
    Rank_Five,
    Rank_Six,
    Rank_Seven,
    Rank_Eight,
    Rank_Nine,
    Rank_Ten,
    Rank_Jack,
    Rank_Queen,
    Rank_King,
    Rank_Count
} Rank;

char* SuitToString(Suit suit)
{
    switch (suit)
    {
    case Suit_None:     return "None";
    case Suit_Clubs:    return "Clubs";
    case Suit_Diamonds: return "Diamonds";
    case Suit_Hearts:   return "Hearts";
    case Suit_Spades:   return "Spades";
    case Suit_Count:    return "Count";
    }
}

char* RankToString(Rank rank)
{
    switch (rank)
    {
    case Rank_None:  return "None";
    case Rank_Ace:   return "Ace";
    case Rank_Two:   return "Two";
    case Rank_Three: return "Three";
    case Rank_Four:  return "Four";
    case Rank_Five:  return "Five";
    case Rank_Six:   return "Six";
    case Rank_Seven: return "Seven";
    case Rank_Eight: return "Eight";
    case Rank_Nine:  return "Nine";
    case Rank_Ten:   return "Ten";
    case Rank_Jack:  return "Jack";
    case Rank_Queen: return "Queen";
    case Rank_King:  return "King";
    case Rank_Count: return "Count";
    }
}

typedef struct Entity Entity;
struct Entity
{
    B32 allocated;

    Rank rank;
    Suit suit;
};

typedef struct Stack Stack;
struct Stack
{
    Entity data[52];
    U64 capacity;
    U64 size;
};

void StackCreate(Stack* stack, U64 size)
{
    stack->size = size;
    stack->capacity = 0;
}

void StackPush(Stack* stack, Entity entity)
{
    stack->data[stack->capacity++] = entity;
}

void StackSort(Stack* stack)
{
    S32 index = rand() % (stack->capacity);

    S32 last = stack->capacity - 1;
    Entity temp = stack->data[index];
    stack->data[index] = stack->data[last];
    stack->data[last] = temp;
}

Entity StackPop(Stack* stack)
{
    StackSort(stack);
    stack->capacity--;
    stack->data[stack->capacity].allocated = 0;
    return stack->data[stack->capacity];
}

void AddCards(Stack* stack)
{
    for (int suit = Suit_None + 1; suit < Suit_Count; suit++)
    {
        for (int rank = Rank_None + 1; rank < Rank_Count; rank++)
        {
            Entity entity = { 0 };
            entity.suit = suit;
            entity.rank = rank;
            entity.allocated = 1;
            StackPush(stack, entity);
        }
    }
}

void PrintCard(Entity* card)
{
    const char* rank = RankToString(card->rank);
    const char* suit = SuitToString(card->suit);

    printf("%s of %s\n", rank, suit);
}

void ToLower(char* string)
{
    while (*string != '\0')
    {
        if (*string >= 'A' && *string <= 'Z')
        {
            *string += 'a' - 'A';
        }
        string++;
    }
}

typedef enum GameMode
{
    GameMode_None,
    GameMode_RedBlack,
    GameMode_HighLow,
    GameMode_InsideOut,
    GameMode_Suit
} GameMode;


int main(void)
{
    GameMode mode = GameMode_RedBlack;

    U64 size = 52;
    Stack cards = { 0 };
    StackCreate(&cards, size);
    AddCards(&cards);

    Entity fourCards[4];
    for (S32 i = 0; i < 4; i++)
    {
        fourCards[i] = StackPop(&cards);
    }

    B32 playing = 1;
    while(playing)
    {
        S32 index = mode - 1;
        Entity card = fourCards[index];

        char input[10];

        switch (mode)
        {
        case GameMode_RedBlack:
        {

            printf("Red or Black: ");
            char* colour;
            if (card.suit == Suit_Spades || card.suit == Suit_Clubs)
            {
                colour = "black";
            }
            else if (card.suit == Suit_Diamonds || card.suit == Suit_Hearts)
            {
                colour = "red";
            }

            if (fgets(input, sizeof(input), stdin) != NULL)
            {
                input[strcspn(input, "\n")] = '\0';
                ToLower(input);
                if (strcmp(input, colour) == 0)
                {
                    printf("Correct you can move on!\n");
                    printf("Card 1: ");
                    PrintCard(&card);
                    mode = GameMode_HighLow;
                }
                else
                {
                    printf("Enter Red or Black again: \n");
                }
            }
        }
        break;
        case GameMode_HighLow:
        {
            printf("Higher or Lower: ");

            Entity previousCard = fourCards[index - 1];
            char* result;
            if (card.rank > previousCard.rank)
            {
                result = "higher";
            }
            else
            {
                result = "lower";
            }

            if (fgets(input, sizeof(input), stdin) != NULL)
            {
                input[strcspn(input, "\n")] = '\0';
                ToLower(input);
                if (strcmp(input, result) == 0)
                {
                    printf("Card 2: ");
                    PrintCard(&card);
                    printf("Correct you can move on!\n");
                    mode = GameMode_InsideOut;
                }
                else
                {
                    printf("Enter Higher or Lower again: \n");
                }
            }
        }
        break;
        case GameMode_InsideOut:
        {
            printf("Inside or Outside: ");

            Entity cardOne = fourCards[0];
            Entity cardTwo = fourCards[1];

            char* result;
            if (card.rank > cardOne.rank && card.rank < cardTwo.rank)
            {
                result = "inside";
            }
            else
            {
                result = "outside";
            }

            if (fgets(input, sizeof(input), stdin) != NULL)
            {
                input[strcspn(input, "\n")] = '\0';
                ToLower(input);
                if (strcmp(input, result) == 0)
                {
                    printf("Card 3: ");
                    PrintCard(&card);
                    printf("Correct you can move on!\n");
                    mode = GameMode_Suit;
                }
                else
                {
                    printf("Enter Inside or Outside again: \n");
                }
            }
        }
        break;
        case GameMode_Suit:
        {
            char* suit = SuitToString(card.suit);
            ToLower(suit);
            printf("Guess the suit: ");

            if (fgets(input, sizeof(input), stdin) != NULL)
            {
                input[strcspn(input, "\n")] = '\0';
                ToLower(input);
                if (strcmp(input, suit) == 0)
                {
                    printf("Card 4: ");
                    PrintCard(&card);
                    printf("You win!\n");
                    playing = 0;
                }
                else
                {
                    printf("Enter Suit again: \n");
                }
            }
            break;
        }
        }
    }
    
    return 0;
}
