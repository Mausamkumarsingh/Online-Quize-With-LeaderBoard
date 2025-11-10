#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// --- Constants ---
#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_NAME_LEN 50
#define LEADERBOARD_FILE "leaderboard.txt"
#define MAX_PLAYERS 100

// --- Data Structures ---

/**
 * @brief Represents a single quiz question.
 * The answer index corresponds to the options array (0=A, 1=B, 2=C, 3=D).
 */
typedef struct {
    char question_text[256];
    char options[MAX_OPTIONS][128];
    int correct_answer_index;
} Question;

/**
 * @brief Represents a player's score for the leaderboard.
 */
typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Player;

// --- Global Data (Quiz Content) ---

Question questions[MAX_QUESTIONS] = {
    {"What is the capital of France?",
        {"A. Berlin", "B. Madrid", "C. Paris", "D. Rome"},
        2 // C. Paris
    },
    {"Which planet is known as the Red Planet?",
        {"A. Jupiter", "B. Mars", "C. Venus", "D. Saturn"},
        1 // B. Mars
    },
    {"What is the chemical symbol for water?",
        {"A. O2", "B. H2O", "C. CO2", "D. NaCl"},
        1 // B. H2O
    },
    {"Who wrote 'To Kill a Mockingbird'?",
        {"A. Ernest Hemingway", "B. F. Scott Fitzgerald", "C. Harper Lee", "D. Mark Twain"},
        2 // C. Harper Lee
    },
    {"What is the largest ocean on Earth?",
        {"A. Atlantic Ocean", "B. Indian Ocean", "C. Arctic Ocean", "D. Pacific Ocean"},
        3 // D. Pacific Ocean
    },
    {"In what year did the Titanic sink?",
        {"A. 1912", "B. 1905", "C. 1918", "D. 1923"},
        0 // A. 1912
    },
    {"What is 7 multiplied by 8?",
        {"A. 54", "B. 56", "C. 64", "D. 78"},
        1 // B. 56
    },
    {"Which element has the atomic number 1?",
        {"A. Oxygen", "B. Helium", "C. Hydrogen", "D. Carbon"},
        2 // C. Hydrogen
    },
    {"What color is chlorophyll?",
        {"A. Blue", "B. Red", "C. Yellow", "D. Green"},
        3 // D. Green
    },
    {"How many continents are there?",
        {"A. 5", "B. 6", "C. 7", "D. 8"},
        2 // C. 7
    }
};

// --- Function Prototypes ---
void display_main_menu();
int run_quiz(const Question* q_list, int count, char *player_name);
void load_leaderboard(Player players[], int *num_players);
void save_leaderboard(const Player *new_player);
void sort_leaderboard(Player players[], int num_players);
void display_leaderboard(const Player players[], int num_players);
void clear_input_buffer();

// --- Main Function ---

int main() {
    // Seed the random number generator for potential future use (e.g., shuffling questions)
    srand((unsigned int)time(NULL));

    int choice;
    char player_name[MAX_NAME_LEN];
    Player leaderboard[MAX_PLAYERS];
    int num_players = 0;

    printf("\n\n--- Welcome to the C Console Quiz! ---\n");

    // Get player name once at startup
    printf("Please enter your name (max %d chars): ", MAX_NAME_LEN - 1);
    // Use fgets for safer string input
    if (fgets(player_name, MAX_NAME_LEN, stdin) == NULL) {
        strcpy(player_name, "Guest");
    } else {
        // Remove trailing newline character added by fgets
        player_name[strcspn(player_name, "\n")] = 0;
    }
    printf("\nHello, %s!\n", player_name);

    do {
        display_main_menu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            choice = 0; // Invalid input
        }
        clear_input_buffer();

        switch (choice) {
            case 1: {
                int score = run_quiz(questions, MAX_QUESTIONS, player_name);
                if (score >= 0) {
                    Player new_score;
                    strcpy(new_score.name, player_name);
                    new_score.score = score;
                    save_leaderboard(&new_score);
                    printf("\n*** Your score has been recorded on the leaderboard! ***\n");
                }
                break;
            }
            case 2:
                num_players = 0; // Reset count before loading
                load_leaderboard(leaderboard, &num_players);
                sort_leaderboard(leaderboard, num_players);
                display_leaderboard(leaderboard, num_players);
                break;
            case 3:
                printf("\nThank you for playing, %s! Goodbye.\n", player_name);
                break;
            default:
                printf("\nInvalid choice. Please enter 1, 2, or 3.\n");
        }
        printf("\n\nPress ENTER to continue...");
        getchar();
    } while (choice != 3);

    return 0;
}

// --- Utility Functions ---

/**
 * @brief Clears any remaining input from the buffer.
 */
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Displays the main menu options.
 */
void display_main_menu() {
    printf("\n==================================\n");
    printf("           MAIN MENU\n");
    printf("==================================\n");
    printf("1. Start Quiz\n");
    printf("2. View Leaderboard\n");
    printf("3. Exit\n");
    printf("----------------------------------\n");
}

/**
 * @brief Runs the quiz, handling questions, answers, and scoring.
 * @param q_list The array of questions.
 * @param count The number of questions in the list.
 * @param player_name The name of the current player.
 * @return The final score of the player, or -1 on error.
 */
int run_quiz(const Question* q_list, int count, char *player_name) {
    int score = 0;
    int i, j;
    char user_answer_char;
    int user_answer_index;

    printf("\n\n--- Starting Quiz ---\n");
    printf("Player: %s\n", player_name);
    printf("Total Questions: %d\n\n", count);

    // Optional: Could implement question shuffling here using time.h and rand()

    for (i = 0; i < count; i++) {
        printf("-------------------------------------------\n");
        printf("Question %d/%d: %s\n", i + 1, count, q_list[i].question_text);

        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("   %s\n", q_list[i].options[j]);
        }

        // Input loop for robust answer checking
        do {
            printf("Your answer (A, B, C, or D): ");
            // Read a single character, then clear buffer
            if (scanf(" %c", &user_answer_char) != 1) {
                clear_input_buffer();
                user_answer_char = ' '; // Force re-try
                continue;
            }
            clear_input_buffer();

            user_answer_char = toupper(user_answer_char);
            user_answer_index = user_answer_char - 'A';

            if (user_answer_index < 0 || user_answer_index >= MAX_OPTIONS) {
                printf("Invalid option. Please enter A, B, C, or D.\n");
            }

        } while (user_answer_index < 0 || user_answer_index >= MAX_OPTIONS);

        // Check Answer
        if (user_answer_index == q_list[i].correct_answer_index) {
            score++;
            printf("CORRECT! Score: %d\n", score);
        } else {
            printf("INCORRECT. The correct answer was %c. (%s)\n",
                   'A' + q_list[i].correct_answer_index,
                   q_list[i].options[q_list[i].correct_answer_index] + 3); // +3 to skip "A. "
        }
        printf("\n");
    }

    printf("===========================================\n");
    printf("QUIZ COMPLETE! Final Score: %d out of %d\n", score, count);
    printf("===========================================\n");

    return score;
}

// --- Leaderboard Functions ---

/**
 * @brief Loads the existing leaderboard data from the file.
 * @param players The array to store the loaded players.
 * @param num_players Pointer to store the number of players loaded.
 */
void load_leaderboard(Player players[], int *num_players) {
    FILE *file = fopen(LEADERBOARD_FILE, "r");
    *num_players = 0;

    if (file == NULL) {
        printf("\n[INFO] Leaderboard file not found. Starting a new leaderboard.\n");
        return;
    }

    // Read data line by line until EOF or max players reached
    while (*num_players < MAX_PLAYERS &&
           fscanf(file, "%d,%[^,\n]", &players[*num_players].score, players[*num_players].name) == 2) {
        (*num_players)++;
    }

    fclose(file);
}

/**
 * @brief Saves a new player's score to the leaderboard file.
 * @param new_player The Player struct to save.
 */
void save_leaderboard(const Player *new_player) {
    // Open file in append mode ("a") to add the new score
    FILE *file = fopen(LEADERBOARD_FILE, "a");

    if (file == NULL) {
        fprintf(stderr, "\n[ERROR] Could not open %s for writing.\n", LEADERBOARD_FILE);
        return;
    }

    // Write in CSV format: Score,Name
    fprintf(file, "%d,%s\n", new_player->score, new_player->name);

    fclose(file);
}

/**
 * @brief Sorts the player array in descending order of score (highest first).
 * Uses a simple Bubble Sort implementation.
 * @param players The array of players to sort.
 * @param num_players The number of players in the array.
 */
void sort_leaderboard(Player players[], int num_players) {
    int i, j;
    Player temp;

    for (i = 0; i < num_players - 1; i++) {
        for (j = 0; j < num_players - i - 1; j++) {
            // Compare scores for descending order
            if (players[j].score < players[j + 1].score) {
                // Swap the players
                temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
}

/**
 * @brief Displays the top 10 entries in the sorted leaderboard.
 * @param players The sorted array of players.
 * @param num_players The total number of players.
 */
void display_leaderboard(const Player players[], int num_players) {
    printf("\n===========================================\n");
    printf("         TOP 10 QUIZ LEADERBOARD\n");
    printf("===========================================\n");
    printf("| Rank | Score | Player Name\n");
    printf("|------|-------|----------------------------------\n");

    if (num_players == 0) {
        printf("|   -  |   -   | No scores recorded yet.\n");
    } else {
        int max_display = (num_players > 10) ? 10 : num_players;
        for (int i = 0; i < max_display; i++) {
            printf("| %-4d | %-5d | %s\n", i + 1, players[i].score, players[i].name);
        }
    }
    printf("===========================================\n");
}