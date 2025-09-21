#include "inverted_search.h"

void search(hash_t *arr, char *str) 
{
    str[0] = tolower(str[0]); // Convert the first character to lowercase

    int index;
    if (isalpha(str[0])) {
        index = str[0] - 'a'; // Index for alphabets (0-25)
    } 
    else if (isdigit(str[0])) {
        index = 26; // Index for numbers (26)
    } 
    else {
        index = 27; // Index for special characters (27)
    }

    if (index < 0 || index > 27) {
        printf("Invalid input\n");
        return;
    }

    main_n *temp = arr[index].link;
    while (temp != NULL) {
        if (strcmp(temp->word, str) == 0) { // Found the word
            printf("Word '%s' found in %d files:\n", str, temp->file_count);

            sub_n *subtemp = temp->sub_link;
            while (subtemp != NULL) {
                printf("In file: %s %d times\n", subtemp->filename, subtemp->word_count);
                subtemp = subtemp->sub_link;
            }
            return;
        }
        temp = temp->main_link;
    }

    // If not found
    printf("Word '%s' not found in database.\n", str);
}
