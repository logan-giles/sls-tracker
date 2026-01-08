#include <stdio.h>
#include <string.h>
#include "slsgrader.h"
#include <unistd.h>


int createskater(char name[], int age, skater *skater_lineup, int * skatersmade, int stance, char country[], char sponsors[][20], int * sponsor_count){ //Lets the user create a skater
    static int count = 0;
    if (count >= SKATERS || stance < 1 || stance > 2){
        return -1;
    }

    if(age < 0 || age > 100) { 
        return -1;
    }
    
    strcpy((skater_lineup[count]).name, name);
    skater_lineup[count].age = age;
    //Add stance
    if(stance == 1){
        strcpy(skater_lineup[count].stance, "Regular");
    } else if(stance == 2){
        strcpy(skater_lineup[count].stance, "Goofy");
    }
    //Add country
    strcpy(skater_lineup[count].country, country);
    //Add Sponsors 
    for(int i = 0; i < *sponsor_count; i++){
        strcpy(skater_lineup[count].sponsors[i], sponsors[i]);
    }

    skater_lineup[count].trick_counter = 0;
    skater_lineup[count].overall_score = 0.0f;
    skater_lineup[count].sponsor_count = *sponsor_count;
    *sponsor_count = 0;
    
    

    count++;
    (*skatersmade) = count;


    return 1;
}

int skater_trick(skater *skater_lineup, char trick_name[], float standard_rating, float steez, float sketch, int skater, int contestants){ //Logs a trick under a specific skater
    if(standard_rating < 0.0 || steez < 0 || sketch < 0 || standard_rating > 10.0 || steez > 10.0 || sketch > 10.0 || skater >= SKATERS || skater < 0 || 
        skater_lineup[skater].trick_counter >= 5 || skater >= contestants){
        return -1;
    }

    


    strcpy(skater_lineup[skater].tricks[skater_lineup[skater].trick_counter].trick, trick_name);
    skater_lineup[skater].tricks[skater_lineup[skater].trick_counter].standard_rating = standard_rating;
    skater_lineup[skater].tricks[skater_lineup[skater].trick_counter].steez = steez;
    skater_lineup[skater].tricks[skater_lineup[skater].trick_counter].sketch = sketch;

    skater_lineup[skater].tricks[skater_lineup[skater].trick_counter].final_rating = calculate_score(standard_rating, steez, sketch);

    (skater_lineup[skater].trick_counter)++;
    printf("Trick Logged\n");
    press_enter();
    clear_screen();
    return 1;
}

float calculate_score(float standard_rating, float steez, float sketch){ //Calculates the score of a trick
    if(standard_rating == 0) {
        return 0;
    }
    return standard_rating - (sketch/(standard_rating * .9f)) + (steez/(standard_rating * .9f));
}

void show_winner(skater *skater_lineup, int contestants){ //Calculates who the winner is and displays it
    float score = 0.0;
    int winner = 0;


    for(int i = 0; i < contestants; i++) {

        for(int j = 0; j < 5; j++) {
          score += skater_lineup[i].tricks[j].final_rating;
        }
       skater_lineup[i].overall_score = score;
       score = 0.0;
    }

    for(int i = 0; i < (contestants -1); i++){
        if(skater_lineup[i].overall_score < skater_lineup[i + 1].overall_score){
            winner = (i + 1);
        }
    }
    clear_screen();
    printf("\nYOUR WINNER IS %s!!!!!! WITH A BEST TRICK SECTION TOTAL SCORE OF: %.1f \n", skater_lineup[winner].name, skater_lineup[winner].overall_score);
}

int display_tricks(int choice, const skater *skater_lineup, int contestants){  //Displays tricks for all skaters or a single skater
    clear_screen();
    if(contestants < 1) { //Checks if any contestants have been logged
        printf("No contestants have been logged, try logging some skaters and tricks!\n");
        press_enter();
        clear_screen();
        return -1;
    } else if(choice < 1 || choice > (contestants + 1)){ //Checks if user choice input was valid
        printf("Error...Invalid Choice\n");
        press_enter();
        clear_screen();
        return -1;

    } else if(choice == 1){ 

            printf("\n****** ALL SKATER TRICKS ******\n");
            
            for(int i = 0; i < contestants; i++){ // outside loop, loops through each skater thats logged
                printf("%d. %s\n", i + 1, skater_lineup[i].name);
                if(skater_lineup[i].trick_counter < 1){
                        printf("No tricks logged.\n");
                } else {
                    for(int j = 0; j < skater_lineup[i].trick_counter; j++){ //Inside loop, loops through the skaters tricks and prints stats
                        
                        printf("Trick #%d\n", j + 1);
                        printf("Trick Name: %-85s\n", skater_lineup[i].tricks[j].trick);
                        printf("Standard Rating: %.1f\tSteez Rating: %.1f\tSketch Rating: %.1f\tFINAL RATING: %.1f\n", skater_lineup[i].tricks[j].standard_rating, skater_lineup[i].tricks[j].steez, skater_lineup[i].tricks[j].sketch, skater_lineup[i].tricks[j].final_rating);
                        printf("\n");
                    }
                    printf("\n");
                }
                
            }
            press_enter();
            clear_screen();
        } else { //Will route to here if they choose a specific skater's tricks to display
        if(skater_lineup[choice - 2].trick_counter < 1){ // checks if the skater has any tricks logged
            printf("\n%s has no tricks logged...\n", skater_lineup[choice - 2].name);
            press_enter();
            clear_screen();
            return -1;
        }

        printf("\n****** %s's TRICKS ******\n", skater_lineup[choice -2].name);
        for(int i = 0; i < skater_lineup[choice - 2].trick_counter; i++){ //Loops through the skaters tricks and prints stats of each
            printf("Trick #%d\n", i + 1);
            printf("Trick Name: %-50s\n", skater_lineup[choice - 2].tricks[i].trick);
            printf("Standard Rating: %.1f\tSteez Rating: %.1f\tSketch Rating: %.1f\tFINAL RATING: %.1f\n", skater_lineup[choice - 2].tricks[i].standard_rating, skater_lineup[choice - 2].tricks[i].steez, skater_lineup[choice - 2].tricks[i].sketch, skater_lineup[choice - 2].tricks[i].final_rating);
            printf("\n");
        }
        press_enter();
        clear_screen();
    }
    

    return 1; //Returns 1 for success
}

int display_skaters(const skater *skater_lineup, int contestants){
    if(contestants < 1){
        return -1;
    }
    
    printf("\n****** SKATERS ******\n");

    for(int i = 0; i < contestants; i++){
        printf("Skater #%d:\nName: %s\nAge: %d\nCountry: %s\nStance: %s\n", i + 1, skater_lineup[i].name, skater_lineup[i].age, skater_lineup[i].country, skater_lineup[i].stance);
        if(skater_lineup[i].sponsor_count > 0){
            printf("Sponsors:\n");
            for(int j = 0; j < skater_lineup[i].sponsor_count; j++){
                printf("%s\n", skater_lineup[i].sponsors[j]);
            }
        }
        printf("\n");
    }

    return 1;
}

int save_competition(const skater *skater_lineup, int contestants){
    if(contestants <= 0){
        printf("Nothing here to save...\n");
        return -1;
    }

    FILE *SLSgrader;

    if((SLSgrader = fopen("SLSgrader.comps", "w")) == NULL) {
        printf("File could not be opened\n");
        return -1;
    }   
    fprintf(SLSgrader, "%d\n", contestants);
    for(int i = 0; i < contestants; i++) {
        fprintf(SLSgrader, "%s\n", skater_lineup[i].name);
        fprintf(SLSgrader, "%d\n", skater_lineup[i].age);
        fprintf(SLSgrader, "%s\n", skater_lineup[i].stance);
        fprintf(SLSgrader, "%s\n", skater_lineup[i].country);
        fprintf(SLSgrader, "%d\n", skater_lineup[i].sponsor_count);
        //Write Sponsors Loop
        for(int j = 0; j < skater_lineup[i].sponsor_count; j++){
            fprintf(SLSgrader, "%s\n", skater_lineup[i].sponsors[j]);
        }
        fprintf(SLSgrader, "%d\n", skater_lineup[i].trick_counter);
        //Write tricks loop - Ratings go: standard, steez, sketch, final_rating
        for(int j = 0; j < skater_lineup[i].trick_counter; j++){
            fprintf(SLSgrader, "%s\n", skater_lineup[i].tricks[j].trick);
            fprintf(SLSgrader, "%.1f %.1f %.1f %.1f\n", skater_lineup[i].tricks[j].standard_rating, skater_lineup[i].tricks[j].steez, skater_lineup[i].tricks[j].sketch, skater_lineup[i].tricks[j].final_rating);
        }
    }
    fclose(SLSgrader);


    printf("Game saved successfully!\n");
    return 1;
}

int load_competition(skater *skater_lineup, int * skaters_made){
    FILE *SLSgrader;
    char buffer[120];

    if((SLSgrader = fopen("SLSgrader.comps", "r")) == NULL) {
        printf("File could not be opened...\n");
        return -1;
    }

    fscanf(SLSgrader, "%d", skaters_made);
    for(int i = 0; i < *skaters_made; i++){
        //Reads Name
        fgetc(SLSgrader);
        fgets(buffer, sizeof(buffer), SLSgrader);
        //Strips Newline and replaces w NULL terminator
        buffer[strcspn(buffer, "\n")] = '\0';
        //Stores name into current competition
        strcpy(skater_lineup[i].name, buffer);
        //Reads and stores age
        fscanf(SLSgrader, "%d", &skater_lineup[i].age);
        //Reads and stores stance
        fgetc(SLSgrader);
        fgets(buffer, sizeof(buffer), SLSgrader);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_lineup[i].stance, buffer);
        //Reads and Stores Country
        fgets(buffer, sizeof(buffer), SLSgrader);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_lineup[i].country, buffer);
        //Reads and stores sponsor count
        fscanf(SLSgrader, "%d", &skater_lineup[i].sponsor_count);
        fgetc(SLSgrader);
        for(int j = 0; j < skater_lineup[i].sponsor_count; j++){
            // Reads and stores sponsor name(s)
            fgets(buffer, sizeof(buffer), SLSgrader);
            buffer[strcspn(buffer, "\n")] = '\0';
            strcpy(skater_lineup[i].sponsors[j], buffer);
        }
        fscanf(SLSgrader, "%d", &skater_lineup[i].trick_counter);
        fgetc(SLSgrader);
        for(int j = 0; j < skater_lineup[i].trick_counter; j++){
            //Reads and Stores Trick Name(s)
            fgets(buffer, sizeof(buffer), SLSgrader);
            buffer[strcspn(buffer, "\n")] = '\0';
            strcpy(skater_lineup[i].tricks[j].trick, buffer);
            //Reads and stores trick ratings
            fscanf(SLSgrader, "%f %f %f %f", &skater_lineup[i].tricks[j].standard_rating, &skater_lineup[i].tricks[j].steez,  &skater_lineup[i].tricks[j].sketch, &skater_lineup[i].tricks[j].final_rating);
        }

    }

    fclose(SLSgrader);

    printf("Competition loaded successfully...\n");
    press_enter();
    return 1;
}

int save_preset(skater *skater_lineup, int choice, int contestants){
    if(presetSkaterCount() >= 10){
        printf("Preset skaters capacity is full, try deleting some to free up space!\n");
        press_enter();
        clear_screen();
        return -1;
    }
    
    if(choice <= 0 || choice > contestants){
        printf("Invalid choice...\n");
        press_enter();
        clear_screen();
        return -1;
    }

    FILE *SLSpreset;
    if((SLSpreset = fopen("SLSpreset.skaters", "a")) == NULL){
        printf("Error openening file\n");
        return -1;
    }
    /* Prints chosen skaters name, age, stance, country, sponsor count, and sponsors to the file */
    fprintf(SLSpreset, "%s\n", skater_lineup[choice - 1].name);
    fprintf(SLSpreset, "%d\n", skater_lineup[choice - 1].age);
    fprintf(SLSpreset, "%s\n", skater_lineup[choice - 1].stance);
    fprintf(SLSpreset, "%s\n", skater_lineup[choice - 1].country);
    fprintf(SLSpreset, "%d\n", skater_lineup[choice - 1].sponsor_count);
    //Write Sponsors Loop
    for(int j = 0; j < skater_lineup[choice - 1].sponsor_count; j++){
        fprintf(SLSpreset, "%s\n", skater_lineup[choice - 1].sponsors[j]);
    }



    printf("%s was saved to your presets...\n", skater_lineup[choice - 1].name);
    press_enter();
    clear_screen();
    fclose(SLSpreset);
    return 1;
}

int load_preset(skater *skater_lineup, int * skatersmade){
    FILE *SLSpreset;
    if((SLSpreset = fopen("SLSpreset.skaters", "r")) == NULL){
        printf("Error openening file\n");
        return -1;
    }

    if(*skatersmade == SKATERS){
        fclose(SLSpreset);
        printf("You currently have the max amount of skaters in your competition\n");
        press_enter();
        clear_screen();
        return -1;
    }

    skater skater_memory[10];
    char buffer[120];
    int skaterCount = 0;
    int choice = 0;

    while(fgets(buffer, sizeof(buffer), SLSpreset)){
        //If loop runs it means theres a name there and it is now in buffer
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].name, buffer);
        //Reads age into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].age);
        //Reads Stance into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].stance, buffer);
        //Reads Country into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].country, buffer);
        //Reads sponsor count into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].sponsor_count);
        //Reads sponsors into skater_memory
        for(int i = 0; i < skater_memory[skaterCount].sponsor_count; i++){
            fgets(buffer, sizeof(buffer), SLSpreset);
            buffer[strcspn(buffer, "\n")] = '\0';
            strcpy(skater_memory[skaterCount].sponsors[i], buffer);
        }
        skaterCount++;
    }
    //Checks if theres any presets to choose from
    if(skaterCount <= 0){
        printf("No presets have been created\n");
        fclose(SLSpreset);
        press_enter();
        clear_screen();
        return -1;
    }

    //Prints off options for presets to choose from
    printf("****** LOAD A SKATER ******\n");
    for(int i = 0; i < skaterCount; i++){
        printf("%d. %s\n", i + 1, skater_memory[i].name);
    }
    scanf("%d", &choice);
    printf("\n");

    //Loads chosen skater into the users competition
    strcpy(skater_lineup[*skatersmade].name, skater_memory[choice - 1].name);
    skater_lineup[*skatersmade].age = skater_memory[choice - 1].age;
    strcpy(skater_lineup[*skatersmade].stance, skater_memory[choice - 1].stance);
    strcpy(skater_lineup[*skatersmade].country, skater_memory[choice - 1].country);
    skater_lineup[*skatersmade].sponsor_count = skater_memory[choice - 1].sponsor_count;
    for(int i = 0; i < skater_lineup[*skatersmade].sponsor_count; i++){
        strcpy(skater_lineup[*skatersmade].sponsors[i], skater_memory[choice - 1].sponsors[i]);
    }
    (*skatersmade)++;

    printf("%s has been loaded to your competition...\n", skater_lineup[*skatersmade - 1].name);
    press_enter();
    clear_screen();
    fclose(SLSpreset);
    return 1;
}

int delete_preset(void){
    FILE *SLSpreset;
    if((SLSpreset = fopen("SLSpreset.skaters", "r")) == NULL){
        printf("Error openening file\n");
        return -1;
    }
    skater skater_memory[10];
    int skaterCount = 0;
    int choice = 0;
    char buffer[120];

     while(fgets(buffer, sizeof(buffer), SLSpreset)){
        //If loop runs it means theres a name there and it is now in buffer
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].name, buffer);
        //Reads age into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].age);
        //Reads Stance into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].stance, buffer);
        //Reads Country into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].country, buffer);
        //Reads sponsor count into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].sponsor_count);
        //Reads sponsors into skater_memory
        for(int i = 0; i < skater_memory[skaterCount].sponsor_count; i++){
            fgets(buffer, sizeof(buffer), SLSpreset);
            buffer[strcspn(buffer, "\n")] = '\0';
            strcpy(skater_memory[skaterCount].sponsors[i], buffer);
        }
        skaterCount++;
    }
    if(skaterCount <= 0){
        printf("There are currently no presets saved...\n");
        press_enter();
        clear_screen();
        fclose(SLSpreset);
        return -1;
    }

    printf("Which preset would you like to remove?\n");
    for(int i = 0; i < skaterCount; i++){
        printf("%d. %s\n", i + 1, skater_memory[i].name);
    }
    scanf("%d", &choice);
    if(choice < 1 || choice > skaterCount){
        printf("Invalid choice...");
        sleep(3);
        return -1;
    }
    choice -= 1;

    fclose(SLSpreset);

    if((SLSpreset = fopen("SLSpreset.skaters", "w")) == NULL){
        printf("Error opening file...\n");
        press_enter();
        clear_screen();
        return -1;
    }
    //Rewrites preset file without the chosen skater
    for(int i = 0; i < skaterCount; i++) {
        if(i == choice)
            continue;

        //Writes the skater_memory into SLSpreset.skaters
        fprintf(SLSpreset, "%s\n", skater_memory[i].name);
        fprintf(SLSpreset, "%d\n", skater_memory[i].age);
        fprintf(SLSpreset, "%s\n", skater_memory[i].stance);
        fprintf(SLSpreset, "%s\n", skater_memory[i].country);
        fprintf(SLSpreset, "%d\n", skater_memory[i].sponsor_count);
        for(int j = 0; j < skater_memory[i].sponsor_count; j++){
            fprintf(SLSpreset, "%s\n", skater_memory[i].sponsors[j]);
        }  
    }

    printf("Succesfully deleted %s's preset\n", skater_memory[choice].name);
    press_enter();
    clear_screen();
    fclose(SLSpreset);
    return 1;
}

int presetSkaterCount(void){
    FILE *SLSpreset;
    if((SLSpreset = fopen("SLSpreset.skaters", "r")) == NULL){
        printf("Error openening file\n");
        return -1;
    }

    skater skater_memory[10];
    int skaterCount = 0;
    char buffer[120];

    while(fgets(buffer, sizeof(buffer), SLSpreset)){
        //If loop runs it means theres a name there and it is now in buffer
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].name, buffer);
        //Reads age into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].age);
        //Reads Stance into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].stance, buffer);
        //Reads Country into skater_memory
        fgets(buffer, sizeof(buffer), SLSpreset);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(skater_memory[skaterCount].country, buffer);
        //Reads sponsor count into skater_memory
        fscanf(SLSpreset, "%d\n", &skater_memory[skaterCount].sponsor_count);
        //Reads sponsors into skater_memory
        for(int i = 0; i < skater_memory[skaterCount].sponsor_count; i++){
            fgets(buffer, sizeof(buffer), SLSpreset);
            buffer[strcspn(buffer, "\n")] = '\0';
            strcpy(skater_memory[skaterCount].sponsors[i], buffer);
        }
        skaterCount++;
    }

    return skaterCount;
}

void press_enter(){
    int c;

    printf("\nPress ENTER to continue...");
    fflush(stdout);
    while((c = getchar()) != '\n' && c != EOF);
    getchar();      
}

void clear_screen() {
    printf("\033[2J\033[H");
    fflush(stdout);
}

