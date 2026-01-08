#include <stdio.h>
#include <string.h>
#define TRICKNAME 50
#define SKATERS 8

typedef struct{
    char trick[TRICKNAME];
    float sketch;
    float steez;
    float standard_rating; 
    float final_rating;
} one_trick;

typedef struct {
    char name[80];
    int age;
    char stance[8];
    char country[30];
    char sponsors[15][20];
    int sponsor_count;
    one_trick tricks[5];
    int trick_counter;
    float overall_score;
} skater;



int createskater(char name[], int age, skater *skater_lineup, int *skatersmade, int stance, char country[], char sponsors[][20], int * sponsor_count);

int skater_trick(skater *skater_lineup, char trickname[], float standard_rating, float steez, float sketch, int skater, int contestants);

void show_winner(skater *skater_lineup, int contestants);

float calculate_score(float standard_rating, float steez, float sketch);

int display_tricks(int choice, const skater *skater_lineup, int contestants);

void press_enter();

void clear_screen();

int display_skaters(const skater *skater_lineup, int contestants);

int save_competition(const skater *skater_lineup, int contestants);

int load_competition(skater *skater_lineup, int * skaters_made);

int save_preset(skater *skater_lineup, int choice, int contestants);

int load_preset(skater *skater_lineup, int * skatersmade);

int delete_preset(void);

int presetSkaterCount(void);

