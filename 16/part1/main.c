#include "../headers/support.h"

int main() {
    printf("\n\n");
    
    //Opening the input file
    FILE *input = fopen("../input.txt", "r");
    if (input == NULL) {
        printf("Error when trying to open the input file\n\n");
        return 1;
    }

    //Creating the map of the tunnels
    valve_t *map = NULL;
    
    //Reading the input file
    valve_t *valves[LINES];
    init_valves(valves);
    {
        char line[LINELEN];
        for (int i = 0; fgets(line, LINELEN, input); i++)
            valves[i] = get_valve(line);   
    }

    //Updating the map
    map = get_map("AA", valves);
    if (map == NULL) {
        printf("Something went wrong when saving the map\nClosing the program...\n\n");
        return 1;
    }

    //Initializing the structures necessary for the algorithm
    int total_pressure = get_max_pressure(map, valves, TIME);

    printf("The maximum amount of pressure that can be released is %d\n\n", total_pressure);  
}