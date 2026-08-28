#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

struct client {
	char name[30];
	char surname[30];
	struct address{
		char street[30];
		int number_street;
		float square_meter;
	}address;
	char username[30];
	char password[30];
	float cost[12][3];
};
typedef struct client client;
void signup_user(client *customer);//Initializing Functions
void login_user(client customer[20] , int count , int *counter);
void view_user(client customer);
void modify_user(client *customer);
void calculate_cost(float sq , client *customer);
void payment(client *customer);
void most_expensive(client *customer);

int main(int argc, char *argv[]) {//Initializing variables
	client customer[20];
	memset(customer, 0, sizeof(customer));
	int count_customers=0 ,logged_in_client=0 , numcustomer , x[20] = {0};
	char char_home;
	printf("\t\t\tHOME SCREEN\n");//Home screen
	do{
		printf("a. Register\nb. Login\nc. Exit");
		printf("\nGive one character: ");
		scanf(" %c" , &char_home);
		if(char_home=='a'){//Register περιοχή
			system("cls");
			if (count_customers >= 20) {
				printf("System is full. Cannot register more than 20 users.\n");
			}else {
				signup_user(&customer[count_customers]);
				count_customers++;
			}
			printf("\t\t\tHOME SCREEN\n");
		}
		else if(char_home=='b'){//User screen
			login_user(customer , count_customers , &logged_in_client);
			system("cls");
			printf("\t\t\t CUSTOMER SCREEN\n");
			do{
				printf("1. View\n2. Modify\n3. Calculate\n");
				if(x[logged_in_client]==2){
					printf("4. Payment\n");
				}
				printf("5. Most Expensive\n6. Logout\n");
				printf("Choose a number: ");
				scanf("%d" , &numcustomer);
				if(numcustomer == 1){
					view_user(customer[logged_in_client]);
				}
				else if(numcustomer == 2){
					modify_user(&customer[logged_in_client]);
				}
				else if(numcustomer == 3){
					calculate_cost(customer[logged_in_client].address.square_meter , &customer[logged_in_client]);
					x[logged_in_client]=2;
				}
				else if(numcustomer == 4 && x[logged_in_client]==2){
					payment(&customer[logged_in_client]);
				}
				else if (numcustomer == 5){
					most_expensive(&customer[logged_in_client]);
				}
				else if (numcustomer == 6) {
					system("cls");
					printf("\n\t\t\tHOME SCREEN\n");
					break;

				}
				else{
					printf("Invalid number.Try again\n");
				}
			}while(1);
		}
		else if(char_home=='c'){//End of program
			break;
		}
		else{
			printf("Wrong character.Try again\n");
		}
	}while(1);
	return 0;
}
void signup_user(client *customer){//Registering a user in the system
	int i;
	printf("Give name: ");
	scanf("%s" , customer->name);
	printf("Give surname: ");
	scanf("%s" , customer->surname);
	printf("Give the street of your place: ");
	scanf("%s" , customer->address.street);
	printf("Give the number of your house: ");
	scanf("%d" , &customer->address.number_street);
	printf("Give the square_meter of your house: ");
	scanf("%f" , &customer->address.square_meter);
	for(i=0 ;i< strlen(customer->surname); i++){
		customer->username[i] = tolower(customer->surname[i]);
	}
	customer->username[i] ='1';
	customer->username[i+1] ='2';
	customer->username[i+2] ='3';
	customer->username[i+3] ='\0';
	printf("Your username is %s \n" , customer->username);
	printf("Give password: ");
	scanf("%s" , customer->password);
	printf("Registration Success");
	sleep(5);
	system("cls");
}
void login_user(client customer[20] , int count , int *counter){//User login to the system
	char username[30] , password[30];
	int i , client;
	*counter=0;
	do{
		printf("Give username: ");
		scanf("%s" , username);
		printf("Give password: ");
		scanf("%s" , password);
		for(i=0 ; i<count ; i++){
			if(strcmp(username , customer[i].username)==0 && strcmp(password , customer[i].password)==0){
				*counter=1;
				client=i;
			}
		}
		if (*counter == 1){
			*counter = client;
			break;
		}
		else{
			printf("Wrong. Try again\n");
		}
	}while(1);
}
void view_user(client customer){//Presentation of all data of the logged-in customer
	printf("Name: %s\n" , customer.name);
	printf("Surname: %s\n" , customer.surname);
	printf("Address street: %s\n" , customer.address.street);
	printf("Address street's number: %d\n" , customer.address.number_street);
	printf("house square_meter: %.2f\n" , customer.address.square_meter);
}
void modify_user(client *customer){//Change details of a logged-in customer
	printf("Give new address street: ");
	scanf("%s" , customer->address.street);
	printf("Give new address street's number: ");
	scanf("%d" , &customer->address.number_street);
	printf("Give new square_meter of the house: ");
	scanf("%f" , &customer->address.square_meter);
}
void calculate_cost(float sq , client *customer){//Calculation of final payment amount for all months
	float kwh , pricekwh;
	int i;
	for(i=0 ; i<12 ; i++){
		do{
			printf("Give the amount of kWh for %d month: " , i+1);
			scanf("%f" , &kwh);
			if(kwh>0){
				break;
			}
			else{
				printf("Invalid number.Please give a positive number\n");
			}
		}while(1);
		customer->cost[i][0] = kwh;
		if(kwh<=1600){
			pricekwh = kwh * 0.005;
		}
		else if(kwh<=2000){
			pricekwh = kwh * 0.008;
		}
		else{
			pricekwh = kwh * 0.009;
		}
		switch (i){
			case 0:
			case 2:
			case 4:
			case 6:
			case 7:
			case 9:
			case 11:
				customer->cost[i][1] = sq * pricekwh * (31.0/365.0);
				break;
			case 1:
				customer->cost[i][1] = sq * pricekwh * (28.0/365.0);
				break;
			default:
				customer->cost[i][1] = sq * pricekwh * (30.0/365.0);
		}
		customer->cost[i][2] = 0;
	}
	printf("Calculations complete!\n");
}
void payment(client *customer){//Payment of the final amount for one month
	int month;
	float money;
	printf("1. January cost: %f\n" , customer->cost[0][1]);
	printf("2. Febuary cost: %f\n" , customer->cost[1][1]);
	printf("3. March cost: %f\n" , customer->cost[2][1]);
	printf("4. April cost: %f\n" , customer->cost[3][1]);
	printf("5. May cost: %f\n" , customer->cost[4][1]);
	printf("6. June cost: %f\n" , customer->cost[5][1]);
	printf("7. July cost: %f\n" , customer->cost[6][1]);
	printf("8. August cost: %f\n" , customer->cost[7][1]);
	printf("9. September cost: %f\n" , customer->cost[8][1]);
	printf("10. October cost: %f\n" , customer->cost[9][1]);
	printf("11. November cost: %f\n" , customer->cost[10][1]);
	printf("12. December cost: %f\n" , customer->cost[11][1]);
	do{
	printf("Give the number of month that you want to pay: ");
	scanf("%d" , &month);
	}while(month<1 || month>12);
	do{
		printf("Give the amount of cost for this month: ");
		scanf("%f" , &money);
		if (fabs(customer->cost[month-1][1] - money) < 0.01){
			(*customer).cost[month-1][2] = 1;
			printf("Payment successful!\n");
			break;
		}
		else{
			printf("Wrong amount.Try again\n");
		}
	}while(1);
}
void most_expensive(client *customer){//Show the month with the largest payment amount
	int  i;
    float max = -1.0;
	for(i=0 ; i<12 ; i++){
		if(customer->cost[i][2] == 1){
			if(max < customer->cost[i][1]){
				max=customer->cost[i][1];
			}
		}
	}
	if (max == -1.0) {
            printf("No month has been paid yet. \n");
            return;
            }
	for(i=0 ; i<12 ; i++){
		if ((*customer).cost[i][2] == 1 && fabs(customer->cost[i][1] - max) < 0.01){
			printf("The most expensive is the %d month\n" , i+1);
			printf("kWh: %.2f\nAmount of cost: %f\n" , customer->cost[i][0] , customer->cost[i][1]);
		}
	}
}
