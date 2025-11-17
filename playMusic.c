#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char title[100];
    char artist[100];
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* head;
    Node* current;
    int no_of_songs;
} Playlist;

Node* CreateNode(const char* title, const char* artist) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newNode->title, title);
    strcpy(newNode->artist, artist);
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

Playlist* CreatePlaylist() {
    Playlist* pl = (Playlist*)malloc(sizeof(Playlist));
    if (pl == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    pl->head = NULL;
    pl->current = NULL;
    pl->no_of_songs = 0;
    return pl;
}

void AddSong(Playlist* pl, const char* title, const char* artist) {
    Node* newNode = CreateNode(title, artist);
    
    if (pl->head == NULL) {
        // First song
        pl->head = newNode;
        pl->head->next = pl->head;
        pl->head->prev = pl->head;
        pl->current = pl->head;
    } else {
        Node* tail = pl->head->prev;
        tail->next = newNode;
        newNode->prev = tail;
        newNode->next = pl->head;
        pl->head->prev = newNode;
    }
    pl->no_of_songs++;
    printf("Song '%s' by %s added successfully!\n", title, artist);
}

int DeleteSong(Playlist* pl, const char* title) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return 0;
    }
    
    Node* temp = pl->head;
    int found = 0;
    
    do {
        if (strcmp(temp->title, title) == 0) {
            found = 1;
            break;
        }
        temp = temp->next;
    } while (temp != pl->head);
    
    if (!found) {
        printf("Song not found!\n");
        return 0;
    }
    
    if (pl->no_of_songs == 1) {
        free(temp);
        pl->head = NULL;
        pl->current = NULL;
        pl->no_of_songs = 0;
    } else {
        if (temp == pl->current) {
            pl->current = temp->next;
        }
        
        if (temp == pl->head) {
            pl->head = temp->next;
        }
        
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        
        free(temp);
        pl->no_of_songs--;
    }
    
    printf("Song deleted successfully!\n");
    return 1;
}

void ShowAll(const Playlist* pl) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    
    printf("\n========== All Songs ==========\n");
    Node* temp = pl->head;
    int count = 1;
    
    do {
        printf("%d. %s '%s' by %s\n", 
               count++,
               (temp == pl->current) ? "[NOW PLAYING]" : "",
               temp->title, 
               temp->artist);
        temp = temp->next;
    } while (temp != pl->head);
    
    printf("===============================\n");
}

void PlayCurrent(const Playlist* pl) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    printf("\n Now Playing: '%s' by %s\n", pl->current->title, pl->current->artist);
}

void PlayNext(Playlist* pl) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    pl->current = pl->current->next;
    PlayCurrent(pl);
}

void PlayPrevious(Playlist* pl) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    pl->current = pl->current->prev;
    PlayCurrent(pl);
}

void Play(Playlist* pl, int num) {
    if (pl->head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    
    printf("\n========== Playing %d Songs ==========\n", num);
    for (int i = 0; i < num; i++) {
        printf("%d. Playing: '%s' by %s\n", i + 1, pl->current->title, pl->current->artist);
        pl->current = pl->current->next;
    }
    printf("========================================\n");
}

void InputSong(char* title, char* artist) {
    printf("Enter song title: ");
    fgets(title, 100, stdin);
    title[strcspn(title, "\n")] = '\0';
    
    printf("Enter artist name: ");
    fgets(artist, 100, stdin);
    artist[strcspn(artist, "\n")] = '\0';
}

void Add(Playlist* pl) {
    char title[100], artist[100];
    InputSong(title, artist);
    AddSong(pl, title, artist);
}

void Delete(Playlist* pl) {
    char title[100];
    printf("Enter song title to delete: ");
    fgets(title, 100, stdin);
    title[strcspn(title, "\n")] = '\0';
    DeleteSong(pl, title);
}

int Menu(Playlist* pl) {
    int good;
    do {
        good = 1;
        printf("\n\n========= Playlist Manager =========\n");
        printf("A - Add a song\n");
        printf("D - Delete a song\n");
        printf("C - Play current song\n");
        printf("N - Play next song\n");
        printf("P - Play previous song\n");
        printf("S - Show all songs\n");
        printf("Q - Quit\n");
        printf("Enter choice: ");
        
        char choice;
        scanf(" %c", &choice);
        while (getchar() != '\n'); 
        
        switch (choice) {
            case 'A':
            case 'a':
                Add(pl);
                break;
            case 'D':
            case 'd':
                Delete(pl);
                break;
            case 'C':
            case 'c':
                PlayCurrent(pl);
                break;
            case 'N':
            case 'n':
                PlayNext(pl);
                break;
            case 'P':
            case 'p':
                PlayPrevious(pl);
                break;
            case 'S':
            case 's':
                ShowAll(pl);
                break;
            case 'Q':
            case 'q':
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
                good = 0;
        }
    } while (!good);
    
    return 1;
}

void DeletePlaylist(Playlist* pl) {
    if (pl == NULL || pl->head == NULL) {
        if (pl != NULL) free(pl);
        return;
    }
    
    Node* temp = pl->head;
    Node* nextNode;
    
    pl->head->prev->next = NULL;
    
    while (temp != NULL) {
        nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
    
    free(pl);
}

int main() {
    Playlist* play_list = CreatePlaylist();
    
    printf("========== Welcome to Playlist Manager ==========\n");
    
    while (Menu(play_list));
    
    DeletePlaylist(play_list);
    printf("\nThank you for using Playlist Manager!\n");
    
    return 0;
}