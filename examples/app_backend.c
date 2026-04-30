/**
 * RigCom Example 6: Mobile App Backend Simulation
 * Demonstrates realistic mobile backend patterns
 */

#include <stdio.h>

typedef struct {
    int id;
    const char *name;
    int score;
} Player;

int compare_players(Player a, Player b) {
    if (a.score > b.score) return 1;
    if (a.score < b.score) return -1;
    return 0;
}

int main(void) {
    Player players[4];
    
    players[0].id = 1;
    players[0].name = "Alice";
    players[0].score = 1000;
    
    players[1].id = 2;
    players[1].name = "Bob";
    players[1].score = 850;
    
    players[2].id = 3;
    players[2].name = "Charlie";
    players[2].score = 950;
    
    players[3].id = 4;
    players[3].name = "Diana";
    players[3].score = 1100;
    
    printf("Player Rankings:\n");
    int i = 0;
    while (i < 4) {
        printf("%d. %s - %d points\n", i + 1, players[i].name, players[i].score);
        i = i + 1;
    }
    
    return 0;
}
