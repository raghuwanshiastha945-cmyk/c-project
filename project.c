#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <time.h>
#include <windows.h>

int main()
{
    system("cls"); // clear screen

    // Title in cyan color
    printf("\033[36m************** TYPING TEST **************\033[0m\n\n");

    // Ask user to choose paragraph
    printf("Choose a paragraph:\n");
    printf("1. About Technology\n");
    printf("2. About Discipline\n");
    printf("3. About Consistency\n\n");

    printf("Enter choice (1-3): ");
    int choice;
    scanf("%d", &choice);
    getchar(); // clear extra '\n' from input buffer

    char paragraph[800];

    // Load paragraph based on choice
    if (choice == 1)
    {
        strcpy(paragraph,
               "Technology continues to evolve every year, shaping the way we work "
               "and communicate.\nIt brings new opportunities for growth and innovation.\n");
    }
    else if (choice == 2)
    {
        strcpy(paragraph,
               "Discipline is the foundation of success in any field.\n"
               "It teaches us how to stay focused even when challenges appear.\n");
    }
    else
    {
        strcpy(paragraph,
               "Consistency turns small efforts into big results.\n"
               "Even a few minutes of practice each day builds strong skills.\n");
    }

    system("cls");

    // Show paragraph to type
    printf("\033[33mTYPE THIS PARAGRAPH:\033[0m\n\n");
    printf("\033[37m%s\033[0m\n", paragraph);

    // Timer info
    printf("\n\033[32mTimer: 60 seconds\nLive colors enabled (Green = correct, Red = wrong)\033[0m\n\n");

    char typed[1000]; // store user-typed characters
    int i = 0;
    int len = strlen(paragraph);

    time_t start = time(NULL); // record start time
    time_t now;

    printf("Start typing:\n\n");

    // Main typing loop (runs until 60 sec or full paragraph typed)
    while (1)
    {
        now = time(NULL);

        // Stop after 60 seconds
        if (difftime(now, start) >= 60)
        {
            printf("\n\n\033[31mTime is up!\033[0m\n");
            break;
        }

        // Stop when user finishes the whole paragraph
        if (i >= len)
        {
            break;
        }

        // Check if a key is pressed
        if (kbhit())
        {
            char ch = getch(); // read key without printing

            // Handle backspace
            if (ch == 8)
            {
                if (i > 0)
                {
                    i--;
                    typed[i] = '\0';
                    printf("\b \b"); // visually remove last character
                }
                continue;
            }

            // LIVE COLOR CHECK
            if (ch == paragraph[i])
            {
                printf("\033[32m%c\033[0m", ch);  // green for correct char
            }
            else
            {
                printf("\033[31m%c\033[0m", ch);  // red for wrong char
            }

            typed[i] = ch;
            i++;
        }
    }

    typed[i] = '\0'; // end typed string

    // Count errors
    int errors = 0;
    for (int j = 0; j < i; j++)
    {
        if (typed[j] != paragraph[j])
        {
            errors++;
        }
    }

    // Calculate WPM and accuracy
    double seconds = difftime(now, start);
    if (seconds == 0) seconds = 1;

    double minutes = seconds / 60.0;
    double wpm = (i / 5.0) / minutes; // 5 chars = 1 word convention
    double accuracy = ((double)(i - errors) / i) * 100.0;

    // RESULTS
    printf("\n\n\033[35m************** RESULTS **************\033[0m\n");

    printf("\033[36mTime used: %.2f seconds\033[0m\n", seconds);
    printf("Characters typed: %d\n", i);

    if (errors == 0)
        printf("\033[32mErrors: %d (Perfect!)\033[0m\n", errors);
    else
        printf("\033[31mErrors: %d\033[0m\n", errors);

    printf("Accuracy: %.2f%%\n", accuracy);
    printf("WPM: %.2f\n", wpm);

    printf("\n\033[36mTest completed. Thank you.\033[0m\n");

    return 0;
}