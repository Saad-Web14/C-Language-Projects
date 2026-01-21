#include <stdio.h>

int main(){
    int type = 0, hours, hourRate = 0, TotalVehiclesParked = 0, totalRevenue = 0, dummy;
    char a;
    printf("\tParking System\n");
    printf("1. Car - Rs100/hr\n");    
    printf("2. Bike - Rs50/hr\n");
    printf("3. Truck - Rs200/hr\n");
    printf("4. Exit\n");

    while( a = 'y'){
        printf("Enter vehicle Type:");
        scanf("%d",&type);
        if (type == 4){
            break;
        }
        printf("\nEnter Parking Hours:");
        scanf(" %d", &hours);
        switch(type){
            case 1:
             hourRate = hours * 100; // for car
             break;

            case 2:  hourRate = hours * 50; // for bike
            break;

            case 3: hourRate = hours * 200; // for Truck
            break;
            default:
           
            printf("Invalid Option\n");
            break;

        }
        
        printf("Do you want to continue? (y/n):\n");
        scanf(" %c", &a);
        TotalVehiclesParked += 1;
        totalRevenue += hourRate; 
         if (a == 'n' ){
            break;
        }


    }

    printf("Total Vehicle Parked: %d\n", TotalVehiclesParked);
    printf("Total revenue collected: %d\n", totalRevenue);
    return 0;

}

































