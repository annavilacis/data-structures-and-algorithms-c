#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 20

//////////////////////////////////////////////////////
// Do either 4.a or 4.b (or both if you prefer :-D) //
//////////////////////////////////////////////////////

// 4.a data structures
typedef struct{
	// Declare the right variables
    int command_id;
    char name[MAX_LENGTH];
} Command;

typedef struct{
	// Declare the right variables
    Command *commands;
    int size;
    int capacity;
} QueueArray;

// 4.a functions
void new_command_queue_array(QueueArray *q, int c_id, char c_name[]){
	// Create and Add a new command to the queue
}

void attend_command_queue_array(QueueArray *q){
	// Attend the first command in the queue
}


// 4.b data structure
typedef struct _command_linked{ //declarem estructura dades que defineix comandes: _command_linked de tipus Command_linked
	// Declare the right variables
    int command_id; 
    char name[MAX_LENGTH];
    struct _command_linked*next_command; //pointer a la següent comanda de la cua
} CommandLinked;

typedef struct{ //declarem estructura dades QueueLinked amb variables corresponents 
	// Declare the right variables
    CommandLinked*first; //pointer a la primera comanda en la cua
    CommandLinked*last; //pointer en la ultima comanda de la cua
} QueueLinked;

// 4.b functions
void new_command_queue_linked(QueueLinked *q, int c_id, char c_name[]){ //creació de la funció per afegir una nova comanda a la cua
	// Create and Add a new command to the queue
    CommandLinked *new_command = (CommandLinked *)malloc(sizeof(CommandLinked)); //creació variable pointer tipus CommandLinked amb memòria dinàmica
    if (new_command == NULL){ //comprovem si la new_command esta buida, no retorna res
    
        printf("Memory allocation failed.\n"); 
        return;
    }
    //asignem valors a la nova comanda
    new_command->command_id = c_id;
    strcpy(new_command->name, c_name);
    new_command->next_command = NULL;
    //verifiquem si la cua esta buida
    if (q->first == NULL) {
        q->first = new_command;
        q->last = new_command;
    }
    //si no esta buida, la nova comanda s'afegeix al final de la cua i s'actualitza el pointer last
    else{
        q->last->next_command = new_command;
        q->last = new_command;
    }
    printf("Nova comanda: id %d, name %s\n",c_id,c_name); //imprimir les noves comandes
}

void attend_command_queue_linked(QueueLinked *q){
	// Attend the first command in the queue
    if(q->first != NULL){ //si la comanda first no esta buida, s'elimina el primer element de la cua i alliberem la memòria
        CommandLinked *temp = q->first;
        q->first = q->first->next_command; //eliminem el primer element de la cua
        printf("Attended: id %d, name %s\n", q->first->command_id, q->first->name); //imprimir les comandes ateses
        free(temp); //alliberem la memòria de la comanda atesa
    }

}

//void ex_4a() {
	// Remove comments if you are implementing ex. 4.a
	/*
    printf("\nExecuting exercise 4a...\n");

    FILE *f_clients = fopen("ex4_input.txt", "r");
    if( f_clients == NULL ){
        printf("File not found! (ex4_input.txt)\n");
        return;
    }

    char instruction[MAX_LENGTH];
    int command_id;
    char name[MAX_LENGTH];
    QueueArray queue = (QueueArray)malloc(sizeof(QueueArray));

    while(fscanf(f_clients, "%s", instruction) > 0){
        if(strcmp(instruction, "new") == 0){
            if(fscanf(f_clients, "%d %s", &command_id, name)>0){
                new_command_queue_array(queue, command_id, name);
            }
            else{
                // ERROR, expected command_id and name
            }
        }
        else if(strcmp(instruction, "attend") == 0){
            attend_command_queue_array(queue);
        }
        else{
            // ERROR, Unknown command
        }
    }
    printf("All commands processed!\n");
    // Free dynamic arrays and data structure
    free(queue->comanda);
    free(queue);
}
*/

void ex_4b(){
	// Remove comments if you are implementing ex. 4.b 
	
	printf("\nExecuting exercise 4b...\n");

    FILE *f_clients = fopen("ex4_input.txt", "r");
    if( f_clients == NULL ){
        printf("File not found! (ex4_input.txt)\n");
        return;
    }

    char instruction[MAX_LENGTH];
    int command_id;
    char name[MAX_LENGTH];
    
    QueueLinked *queue = (QueueLinked *)malloc(sizeof(QueueLinked));
    if (queue == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    queue->first = NULL;
	queue->last = NULL;

    while(fscanf(f_clients, "%s", instruction) > 0){
        if(strcmp(instruction, "new") == 0){
            if(fscanf(f_clients, "%d %s", &command_id, name)>0){
                new_command_queue_linked(queue, command_id, name);
            }
            else{
                // ERROR, expected command_id and name
            }
        }
        else if(strcmp(instruction, "attend") == 0){
            attend_command_queue_linked(queue);
        }
        else{
            // ERROR, Unknown command
        }
    }
    printf("All commands processed!\n");
    
    // Free linked list and data structure
    while(queue->first != NULL){
    	CommandLinked *aux = queue->first->next_command;
    	free(queue->first);
    	queue->first = aux;
    }
    free(queue);
}


int main(){
	ex_4b();
}