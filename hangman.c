#include <stdio.h>
#include <stdlib.h>

struct HangmanWord {
    char *secret;
    char *guessed;
};



int strlen(char *wort) {
    int sz = 0;
    for (; wort[sz] != '\0'; sz++)
        ;
    return sz;
}

void dump(char *wort) {
    for (int i = 0; wort[i] != '\0'; i++) {
        printf("%c ", wort[i]);
    }
    printf("\n");
}

int is_upper(char c) {
    return c >= 'A' && c <= 'Z';
}

int is_lower(char c) {
    return c >= 'a' && c <= 'z';
}

char normalize(char c) {
    if (!is_upper(c) && !is_lower(c)) // !(is_upper(c) || is_lower(c)) -> De Morgan
        return -1;
    if (is_upper(c))
        return c + ('a' - 'A');
    else
        return c;
}

int reveal(struct HangmanWord *hw, char c) {
    if (strlen(hw->secret) == 0 || strlen(hw->secret) != strlen(hw->guessed))
        return -1;
    int hits;
    for (int i = 0; hw->secret[i] != '\0'; i++) {
        if (hw->secret[i] == c) {
            hw->guessed[i] = c; 
            hits++;
        }
    }
    return 0;
}

char ask(){
        char c;
        printf("Enter a letter:");
        scanf("%c", &c);
        return c;
}



char* init(int sz, char c) {
    char *wort = malloc(sizeof(char)*sz + 1);
    for (int i = 0; i < sz; i++) {
        wort[i] = c;
    }
    wort[sz] = '\0';
    return wort;
}

int main() {
    struct HangmanWord hw ={
        .secret = "1231233",
        .guessed = init(strlen("1231233"), '?')

    };
    char c;
    const int trys = 10;
    for(int i; i < trys || !reveal(&hw); i++){
        dump(hw.guessed);
        if(reveal(&hw, ask())>0){
            i--;
        }
        }

    free(hw.guessed);
    
    

    return 0;
}
