
/// ============
/// Library & Dependencies
/// ============



#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define PATH_INPUT_DATA "input.txt"


/// ============
/// Structures & Global Variables
/// ============


/// ============================
// File reading

typedef struct dynamic_array_1D{
    int *values ;
    size_t size ;
} dyn_arr_1D;


/// ============================
// Values processing

typedef struct value_details{
    int value ;
    int counter ;
} value_details ;

typedef struct dynamic_value_list{
    value_details* value_list ;
    size_t size ;
} dyn_value ;


/// ============
/// Functions
/// ============


dyn_arr_1D read_file_data(){

    FILE* data_file = NULL ;

    data_file = fopen( PATH_INPUT_DATA, "r" );

    /// Backup check if file wasn't find
    if( data_file == NULL ){
        printf("Error // Couldn't find the file") ;
        return (dyn_arr_1D){NULL, 0} ;
    }

    // Initialize the first cell
    dyn_arr_1D data ;
    data.values = NULL ;

    data.values = (int*) malloc(sizeof(int)) ;

    if( data.values == NULL ){
        printf("ERROR-Couldn't create the array (dynmemory)");
        return (dyn_arr_1D){NULL, 0} ;
    }

    fscanf(data_file, "%i", &(data.values[0])) ;


    /// LOOP
    int line_value ; // The placeholder for receiving the value of each line
    unsigned int file_line ;

    for(file_line = 1 ; // We start by one because we already set the value "0"
        fscanf( data_file, "%i", &line_value ) > 0 ; // Read the value
        file_line++ ){

        fgetc(data_file) ; // Get rid of "\n" of each line

        /// --- Resize the dynamic array:
        int *temp_pointer ;
        temp_pointer = (int*) realloc( data.values, sizeof(int)*(file_line+1) ) ;

        if( temp_pointer == NULL){
            printf("ERROR-Couldn't create the array (dynmemory)");
            free(data.values) ;
            return (dyn_arr_1D){NULL, 0} ;
        }

        data.values = temp_pointer ;

        /// --- Add the value in the newly created space:

        data.values[file_line] = line_value ;
        //printf("%i - %i\n", file_line, line_value) ;
    }

    data.size = file_line ;

    return data ;
}


void display_data(dyn_arr_1D data){

    for(size_t i=0; i<data.size; i++){
        printf("Line %zu: %i\n", i, data.values[i]) ;
    }

}


void count_or_append_element(dyn_value *value_counter, int input_value){

    /// Check if the value is already logged into the value_counter listing...
    for(size_t i=0; i<value_counter->size; i++){

        int value_at_i = value_counter->value_list[i].value ;

        if(value_at_i == input_value){
            (value_counter->value_list[i].counter) ++ ;
            return ; // We stop once we found the value once.
        }
    }

    /// ELSE: the value wasn't found, we need to append it to the listing!
    // We add one more space to the current "value_counter" list of value.

    (value_counter->size)++ ;

    value_details *temp_pointer = NULL ;
    temp_pointer = (value_details*) realloc(value_counter->value_list, sizeof(value_details) * value_counter->size);

    if( temp_pointer == NULL ){
        printf("ERROR-Dynamic Alloc for value_details didn't work...") ;

        free(value_counter->value_list) ;
        exit(1) ;
    }

    // The space is available now...
    value_counter->value_list = temp_pointer ;

    // INITIALIZATION - Let's fill it in here with the value:
    value_counter->value_list[(value_counter->size)-1].value = input_value ;
    value_counter->value_list[(value_counter->size)-1].counter = 1 ;

    return ;
}


void show_value_counter(dyn_value value_counter){

    printf("===\n") ;
    printf("Value Counter Display\n") ;
    printf("===\n") ;

    for(int i=0; i<value_counter.size; i++){
        printf("N.%i - ", i) ;
        printf("Value = %i \t", value_counter.value_list[i].value) ;
        printf("Counter = %i\n", value_counter.value_list[i].counter) ;
    }
}


void maximum_3_finder(value_details maximum_values[3], dyn_value value_counters){

    /// We temporary set all max values to the first cell:
    for(int i=0; i<3; i++){
        maximum_values[i].value = value_counters.value_list[0].value ;
        maximum_values[i].counter = value_counters.value_list[0].counter;
    }

    /// Now we check all the other values!
    for(int i=1; i<value_counters.size; i++){

        // Max: N.1
        int max_checked = 0 ;
        if(value_counters.value_list[i].counter > maximum_values[max_checked].counter){

            maximum_values[max_checked].value = value_counters.value_list[i].value ;
            maximum_values[max_checked].counter = value_counters.value_list[i].counter;

            // To avoid having duplicates amongst the 3 maximum, we skip the check
            // for the other ones!
            continue ;
        }

        // Max: N.2
        max_checked = 1 ;
        if(value_counters.value_list[i].counter > maximum_values[max_checked].counter){

            maximum_values[max_checked].value = value_counters.value_list[i].value ;
            maximum_values[max_checked].counter = value_counters.value_list[i].counter;
            continue ;
        }

        // Max: N.3
        max_checked = 2 ;
        if(value_counters.value_list[i].counter > maximum_values[max_checked].counter){

            maximum_values[max_checked].value = value_counters.value_list[i].value ;
            maximum_values[max_checked].counter = value_counters.value_list[i].counter;
            continue ;
        }
    }

}



void display_max(value_details maximum_list[3]){

    printf("Top 3 most occurring values:\n") ;

    for(int i=0; i<3; i++){
        printf("%i. %i \t(occurred: %i)\n", i+1, maximum_list[i].value, maximum_list[i].counter) ;
    }

    printf("\n") ;

}




/// ============
/// MAIN()
/// ============

int main(){

    // We create the data here:
    dyn_arr_1D data = read_file_data() ;

    // If you need to see the array loaded in the memory!
    /// display_data(data) ;

    // Let's get into getting the top 3 used values and obtain the secret code now!

    dyn_value value_counters = {NULL, 0} ;
    // This list will evolve dynamically using the data we have in the "data" list.

    for(size_t line=0 ; line<data.size; line++){

        count_or_append_element( &value_counters, data.values[line] );
    }

    // If you need to see the final counting for all elements:
    /// show_value_counter(value_counters) ;

    /// NOTE FOR SELF:
    // I would like to sort this value_counter listing, and pick the 3 top answers that occurs the most.
    // But I'm thinking this is pretty costly on instruction amount... I'm looking for something quicker for
    // performance improvement to see how low I can bring it.

    // So a 3-max-finder functions it is.

    value_details maximum_values[3] ;
    maximum_3_finder(maximum_values, value_counters) ;


    /// Final display:
    display_max(maximum_values) ;

    int result = maximum_values[0].value * maximum_values[1].value * maximum_values[2].value ;
    printf("Result = %i", result) ;

    return 0 ;
}
