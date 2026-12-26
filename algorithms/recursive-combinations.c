#include <stdio.h>

#define SIZE 15

typedef struct {
	// Declare the right variables
	int number[SIZE];       //declarem estructura de dades primer amb una array d'enters amb tamany 15
	char verifier;          //declare
} Password;


void print_password(Password *password, int size){
	// Auxiliary function to print the password data
	printf("Password: ");
    for (int i = 0; i < size; i++) {
    	printf("%d", password->number[i]);
	}
    printf(" %c\n", password->verifier);
}

const char verifier_char[]={'I','U','E','A','O'};


int decipher(Password *password, int digit_idx, int current_sum) {
	// Function to print and count the valid passwords
	// Do the exercise here...
	int contador = 0;               //inicialitzem contador de contrasenyes a 0
	if (current_sum>15){            //mirem que la suma dels numeros sigui menor o igual que 15 (cas base)
		return contador; 
	}
    //PAS RECURSIU
	if (current_sum !=0 && digit_idx !=0){      //si la suma és diferent a 0 i els digits també 
		print_password(password, digit_idx);    //aleshores imprimim la contrasenya
		contador = 1;                           //1 contrasenya
	}
	for (int i = 3; i <=9; ++i){                                      //for loop entre 3 i 9 (únics possibles)
		password->number[digit_idx] = i;                              //el número corresponent a l'iídex serà el digit del for
		password->verifier= verifier_char[(current_sum+i)%5];         //la lletra serà el mòdul de la suma més el digit entre 5
		contador += decipher (password, digit_idx+1, current_sum+i);  //incrementem contador de contrasenyes cridant recursivament la funció per tornar a fer el procés
	}
	return contador;                //retornem el comptador
}

int main() {
    // Declare a Password variable
    Password password;

    // Call the decipher function with initial parameters
    printf("Number of passwords: %d\n", decipher(&password, 0, 0));

    return 0;
}