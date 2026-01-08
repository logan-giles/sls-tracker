#include <stdio.h>
#include <string.h>
#include "slsgrader.h"
#include <unistd.h>

int main () {
    float steez = 0.0f; //Variables
    float standard_rating = 0.0f;
    float sketch = 0.0f;
    char name[80];
    int age = 0;
    skater competition_skaters[8];
    int contestants = 0;
    int * skatersmade = &contestants;
    int input = 0;
    char trick_name[TRICKNAME];
    int choice = 0;
    int stance_choice = 0;
    char country[30];
    char sponsors[15][20];
    int sponsor_count = 0;
    int * sponsorCountPointer = &sponsor_count;
    char c;
    char saveCheck;
    


    FILE *SLSgrader; 

    if((SLSgrader = fopen("SLSgrader.comps", "a+")) == NULL) {
        printf("File could not be opened\n");
    }   

    while(1) { //Main Loop Beginning

        printf("\n****** STREET LEAGUE SKATEBOARDING BEST TRICK SECTION TRACKER ******\n");
        printf("1. Add Skater\n2. Log a trick\n3. View Skaters\n4. Trick Log\n5. GAMES OVER SHOW WINNER\n6. Load Competition\n7. Save Current Competition\n8. Preset Skaters\n9. Exit\n");//Menu Print

        scanf("%d", &input);
        


        switch(input) { //Switch case options
            case 1: //Add a skater
            reroute: 
                printf("****** ADD A SKATER ****** \n");
                //Name Input
                printf("Name:\n");
                getchar();
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                //Age Input
                printf("\nAge:\n");
                scanf("%d", &age);
                printf("\nChoose Stance:\n1.Regular     2. Goofy\n");
                scanf("%d", &stance_choice);
                // Country Input
                printf("\nRepresenting: (Country)\n");
                getchar();
                fgets(country, sizeof(country), stdin);
                country[strcspn(country, "\n")] = '\0';
                //Sponsors Input
                printf("\nWould you like to add sponsors?[Y/N]\n");
                scanf(" %c", &c);
                if(c == 'Y'){
                    printf("(Max Sponsors = 15)\n");
                    for(int i = 0; i < 15; i++){
                        printf("Sponsor #%d: ", i + 1);
                        getchar();
                        fgets(sponsors[i], sizeof(sponsors), stdin);
                        sponsors[i][strcspn(sponsors[i], "\n")] = '\0';
                        sponsor_count++;
                        printf("\nAdd another? [Y/N]\n");
                        scanf(" %c", &c);
                        if(c == 'Y'){
                            continue;
                        } else if(c == 'N'){
                            break;
                        }
                    }
                }


                if(createskater(name, age, competition_skaters, skatersmade, stance_choice, country, sponsors, sponsorCountPointer) == -1) { //Adds skater profile
                    printf("Skater addition failed...try again\n");
                    press_enter();
                    clear_screen();
                } else if(saveCheck == 'Z'){
                    save_preset(competition_skaters, contestants, contestants);
                } else {
                    printf("%s was added to the competition.\n", competition_skaters[*skatersmade - 1].name);
                    press_enter();
                    clear_screen();
                }

                break;
            case 2: //Log a trick
                printf("****** TRICK LOGGER ******\n");
                //Choosing Skater to log trick under
                printf("Which Skater did the trick?\n");
                for(int i = 0; i < contestants; i++){ //Lists all skaters created to select which skater we want to log the trick for
                    printf("%d.%s\n", (i + 1), competition_skaters[i].name);
                }
                scanf("%d", &input);
                //Trick Name Input
                getchar();
                printf("\nTrick Name:\n");
                fgets(trick_name, sizeof(trick_name), stdin);
                trick_name[strcspn(trick_name, "\n")] = '\0';
                if(competition_skaters[input - 1].trick_counter >= 5 || input > contestants){
                    printf("Tricks are either full or bad input...\n");
                    press_enter();
                    clear_screen();
                }
                //If user inputs fail as the trick name it auto zeros out all scores for trick instance
                if(strcmp(trick_name, "FAIL") == 0 || strcmp(trick_name, "fail") == 0 || strcmp(trick_name, "Fail") == 0){
                    skater_trick(competition_skaters, trick_name, 0, 0, 0, (input -1), contestants);
                    continue;
                }
                //User inputs trick rating
                printf("\nOn a scale 1-10, rate the trick on a standard level excluding all factors:\n");
                scanf("%f", &standard_rating);
                printf("\nOn a scale 1-10, rate the tricks sketch:\n");
                scanf("%f", &sketch);
                printf("\nOn a scale 1-10, rate the tricks steez:\n");
                scanf("%f", &steez);
                printf("\n");

                if(skater_trick(competition_skaters, trick_name, standard_rating, steez, sketch, (input-1), contestants) == -1){ //Inserts all inputs into function to log the trick and checks if it worked
                    printf("Error...Trick Addition Failed...Make sure inputs are on the correct scale and not negative\n");
                    press_enter();
                    clear_screen();
                }
                break;
          case 3: //Skater Display
                if(display_skaters(competition_skaters, contestants) == -1){
                    printf("No skaters are in this competition, add some!\n");
                    press_enter();
                    clear_screen();
                    continue;
                } else {
                    press_enter();
                    clear_screen();
                }
                break;
            case 4: //Trick Log Display
                printf("****** TRICK LOG ******\n");
                printf("Would you like to view:\n1. All Skaters Tricks\n");
                for(int i = 0; i < contestants; i++) {
                    printf("%d. %s\n", i + 2, competition_skaters[i].name);
                }
                scanf("%d", &choice);

                display_tricks(choice, competition_skaters, contestants);
                break;
            case 5: //Show Winner 
                show_winner(competition_skaters, contestants); //Function compiles all scores, decides and prints who won the competition
                return 0;
                break;
            case 6: //Load Game
                load_competition(competition_skaters, skatersmade);
                break;
            case 7: //save game
                save_competition(competition_skaters, contestants);
                break;
            case 8: //Save or load a preset skater
                clear_screen();
                printf("****** PRESET SKATERS ******\n");
                printf("Would you like to:\n1. Save a skater\n2. Load a skater?\n3. Delete a skater preset?\n");
                scanf("%d", &input);

                switch(input){
                    case 1: //Save a skater
                        clear_screen();
                        if(contestants <= 0) {
                            printf("No skaters have been created yet, would you to make one to save? [Y/N]\n");
                            scanf(" %c", &c);
                            if(c == 'Y'){
                                saveCheck = 'Z';
                                goto reroute;
                            } else {
                                clear_screen();
                                break;
                            }
                        }

                        printf("Which skater would you like to save?\n");
                        for(int i = 0; i < contestants; i++){
                            printf("%d: %s\n", i + 1, competition_skaters[i].name);
                        }
                        scanf("%d", &choice);
                        save_preset(competition_skaters, choice, contestants);
                        break;
                    case 2: //Load a Skater
                        load_preset(competition_skaters, skatersmade);
                        break;
                    case 3: //Delete a preset
                        delete_preset();
                        break;
                    default:
                        printf("Invalid input...\n");
                        sleep(3);
                        clear_screen();
                        break;
                }

                break;
            case 9:
                clear_screen();
                printf("\nAre you sure you want to exit? Any unsaved progress will be lost[Y/N]\n");
                scanf(" %c", &c);
                if(c == 'Y'){
                    printf("Exiting competition...\n");
                    return 0;
                } else if(c == 'N'){
                    break;
                } else {
                    printf("Wrong input, try again...\n");
                    sleep(3);
                    clear_screen();
                }
            default:
                printf("Invalid input try again\n");
                break;
        }
    }




    return 0;
}