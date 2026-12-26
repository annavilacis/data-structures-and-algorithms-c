#include <stdio.h>
#include <string.h>



int valid_sol(int scores[], int N, int matches[][2], int index){

    //cas base
    if(index == (N*(N-1))/2){
        for(int i=0; i<N; i++){
            if(scores[i] < 0){
                return 0;
            }
        }
        return 1;
    }

    int team1 = matches[index][0]; //equip 1 és el valor que trobem a la fila de l'index a la primera columna de la matriu dels partits
    int team2 = matches[index][1]; //equip 2 és el valor que trobem a la fila de l'index a la segona columna de la matriu dels partits
    int count = 0;

    //team 1 guanya
    scores[team1] -= 3;
    count += valid_sol(scores, N, matches, index+1); //crida recursiva
    scores[team1] += 3; //restaurem

    //team 2 guanya
    scores[team2] -= 3;
    count += valid_sol(scores, N, matches, index+1); //crida recursiva
    scores[team2] += 3; //restaurem

    //empat
    scores[team1] -= 1;
    scores[team2] -= 1;
    count += valid_sol(scores, N, matches, index + 1); //crida recursiva
    scores[team1] += 1;
    scores[team2] += 1;

    return count;
    
}

int main(){
    int N = 3;
    int scores[3] = {3,3,3};
    int matches[3][2] = {
        {0,1},
        {0,2},
        {1,2}
    };
    int index = 0;

    printf("Número possible: %d", valid_sol(scores, N, matches, index));
    return 0;
}