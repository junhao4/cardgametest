#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DECK_SIZE 52
#define MAX_PLAYERS 10
#define MAX_HAND 52

typedef struct {
    int rank;   // 2-14 (11=J,12=Q,13=K,14=A)
    int suit;   // 0-3
} Card;

typedef struct {
    Card hand[MAX_HAND];
    int handSize;
} Player;

static const char *SUITS[] = {"Clubs", "Diamonds", "Hearts", "Spades"};

const char* rank_to_str(int rank) {
    switch (rank) {
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        case 14: return "A";
        default: return NULL;
    }
}

void print_card(Card c) {
    const char *r = rank_to_str(c.rank);
    if (r) {
        printf("%s of %s", r, SUITS[c.suit]);
    } else {
        printf("%d of %s", c.rank, SUITS[c.suit]);
    }
}

void build_deck(Card deck[DECK_SIZE]) {
    int idx = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 2; rank <= 14; rank++) {
            deck[idx].rank = rank;
            deck[idx].suit = suit;
            idx++;
        }
    }
}

void shuffle_deck(Card deck[DECK_SIZE]) {
    // Fisher-Yates
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

int draw_card(Card deck[DECK_SIZE], int *top, Card *out) {
    if (*top >= DECK_SIZE) return 0; // deck empty
    *out = deck[*top];
    (*top)++;
    return 1;
}

void clear_screen_fake(void) {
    // Portable-ish: just prints many newlines so previous hand is off-screen
    for (int i = 0; i < 40; i++) puts("");
}

void wait_enter(void) {
    printf("Press ENTER to continue...");
    fflush(stdout);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void show_hand(Player *p) {
    printf("Your hand (%d cards):\n", p->handSize);
    for (int i = 0; i < p->handSize; i++) {
        printf("  %2d) ", i + 1);
        print_card(p->hand[i]);
        printf("\n");
    }
}

char read_choice(void) {
    char buf[64];
    if (!fgets(buf, sizeof(buf), stdin)) return '\0';
    // find first non-space char
    for (size_t i = 0; i < strlen(buf); i++) {
        if (buf[i] != ' ' && buf[i] != '\t' && buf[i] != '\n' && buf[i] != '\r')
            return (char)buf[i];
    }
    return '\0';
}

int main(void) {
    srand((unsigned)time(NULL));

    int numPlayers = 0;
    printf("How many players? (2-%d): ", MAX_PLAYERS);
    if (scanf("%d", &numPlayers) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    // consume leftover newline after scanf
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    if (numPlayers < 2 || numPlayers > MAX_PLAYERS) {
        printf("Players must be between 2 and %d.\n", MAX_PLAYERS);
        return 1;
    }

    Player players[MAX_PLAYERS];
    for (int i = 0; i < numPlayers; i++) {
        players[i].handSize = 0;
    }

    Card deck[DECK_SIZE];
    build_deck(deck);
    shuffle_deck(deck);

    int top = 0; // index of next card to draw

    // Deal 1 card to each player sequentially, then another card to each sequentially.
    for (int round = 0; round < 2; round++) {
        for (int p = 0; p < numPlayers; p++) {
            Card c;
            if (!draw_card(deck, &top, &c)) {
                printf("Deck ran out while dealing.\n");
                return 1;
            }
            players[p].hand[players[p].handSize++] = c;
        }
    }

    clear_screen_fake();
    printf("Dealing complete. Nobody has seen their cards yet.\n");
    wait_enter();

    // Turn-by-turn device passing
    for (int p = 0; p < numPlayers; p++) {
        clear_screen_fake();
        printf("=== PASS THE DEVICE ===\n");
        printf("Hand the device to Player %d.\n", p + 1);
        wait_enter();

        clear_screen_fake();
        printf("Player %d: You may now view your cards.\n", p + 1);
        wait_enter();

        int done = 0;
        while (!done) {
            clear_screen_fake();
            printf("Player %d's turn\n", p + 1);
            printf("-----------------\n");
            show_hand(&players[p]);
            printf("\nDeck remaining: %d\n", DECK_SIZE - top);
            printf("\nChoose: [d]raw a card, [p]ass to next player: ");
            fflush(stdout);

            char choice = read_choice();
            if (choice == 'd' || choice == 'D') {
                if (players[p].handSize >= MAX_HAND) {
                    printf("Your hand is full (somehow!).\n");
                    wait_enter();
                    continue;
                }

                Card c;
                if (!draw_card(deck, &top, &c)) {
                    printf("\nThe deck is empty! You cannot draw.\n");
                    wait_enter();
                    continue;
                }
                players[p].hand[players[p].handSize++] = c;

                printf("\nYou drew: ");
                print_card(c);
                printf("\n");
                wait_enter();
            } else if (choice == 'p' || choice == 'P') {
                done = 1;
            } else {
                printf("\nInvalid choice.\n");
                wait_enter();
            }
        }

        clear_screen_fake();
        printf("Player %d has finished and passed the device.\n", p + 1);
        wait_enter();
    }

    clear_screen_fake();
    printf("All players have taken their turns.\n");
    printf("Game flow complete (no scoring/winner implemented).\n");
    return 0;
}
