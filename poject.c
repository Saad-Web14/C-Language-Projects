#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct hospital{
    char city[20];
    char name[30];
    int id;
    int beds;
    int bedPrice;
    float ratings;
    int reviews;
};
struct patient{
    char name[20];
    int id;
    int age;
    char condition[20];
    int hospitalId;
};
void saveHospitalsToFile(struct hospital hos[], int nhos) {// save data of hospitals
    FILE *fp = fopen("hospitals.txt", "w");
    if (fp == NULL){// if fail to open
         printf("Error opening hospitals file!\n");
         return;}

    for (int i = 0; i < nhos; i++) {
        fprintf(fp, "%s %s %d %d %d %f %d\n",
                hos[i].name,
                hos[i].city,
                hos[i].id,
                hos[i].beds,
                hos[i].bedPrice,
                hos[i].ratings,
                hos[i].reviews);
    }
    fclose(fp);
}

int loadHospitalsFromFile(struct hospital hos[]) {
    FILE *fp = fopen("hospitals.txt", "r");// open for reading
    if (fp == NULL) {// if fail to open
        printf("No hospital data file found.\n");
        return 0;
    }

    int i = 0; //counter
    while (fscanf(fp, "%s %s %d %d %d %f %d",
                  hos[i].name,
                  hos[i].city,
                  &hos[i].id,
                  &hos[i].beds,
                  &hos[i].bedPrice,
                  &hos[i].ratings,
                  &hos[i].reviews) != EOF) {// read until end of file
        i++;
    }

    fclose(fp);
    return i;
}
void savePatientsToFile(struct patient pat[], int npat) {// save data of patients
    FILE *fp = fopen("patients.txt", "w");
    if (fp == NULL) {// if fail to open
        printf("Error opening patients file!\n");
        return;
    }

    for (int i = 0; i < npat; i++) {
        fprintf(fp, "%s %d %d %s %d\n",
                pat[i].name,
                pat[i].id,
                pat[i].age,
                pat[i].condition,
                pat[i].hospitalId);
    }

    fclose(fp);// Data Saved permanently
    printf("Patient data saved successfully.\n");
}
int loadPatientsFromFile(struct patient pat[]) {//read file
    FILE *fp = fopen("patients.txt", "r");
    if (fp == NULL) {
        printf("No patient data file found.\n");
        return 0;
    }

    int i = 0;// counter
    while (fscanf(fp, "%s %d %d %s %d",
                  pat[i].name,
                  &pat[i].id,
                  &pat[i].age,
                  pat[i].condition,
                  &pat[i].hospitalId) != EOF) {// get data until end of file
        i++;
    }

    fclose(fp);
    return i;
}



void addPatients(struct patient pat[],int npat){// add patients
    for(int i=0;i<npat;i++){
        printf("\nEnter details of Patient %d\n", i + 1);
        printf("Patient Name: ");
        scanf("%19s", pat[i].name);
        printf("Patient ID: ");
        scanf("%d", &pat[i].id);
        printf("Patient Age: ");
        scanf("%d", &pat[i].age);
        printf("Patient Condition: ");
        scanf("%19s", pat[i].condition);
        printf("Hospital ID: ");
        scanf("%d", &pat[i].hospitalId);
        printf("Patient saved successfully!\n");
    }    
}
void DisplayPatients(struct patient pat[], int npat, struct hospital hos[], int nhos) {
 printf("%-2s %-20s %-3s %-4s %-15s %-20s\n", "Sr", "Patient Name", "Age",
     "ID", "Condition", "Hospital Name");
    for (int i = 0; i < npat; i++) {
        char hospitalName[30] = "Not Found";// If Hospital ID doesnot exist

        for (int j = 0; j < nhos; j++) {
            if (pat[i].hospitalId == hos[j].id) {
                strcpy(hospitalName, hos[j].name);// copy name of the hospital according to the ID
                break;
            }
        }

        printf("%-2d %-20s %-3d %-4d %-15s %-20s\n",
               i+1, pat[i].name, pat[i].age, pat[i].id,
               pat[i].condition, hospitalName);// print patient details with formatting
    }
}

void addHospitals(struct hospital hos[], int nhos){ // add hospitals details
    for (int i = 0; i < nhos; i++) {
        printf("\nEnter details of Hospital %d\n", i + 1);
        printf("Hospital Name: ");
        scanf("%29s", hos[i].name);
        printf("City: ");
        scanf("%19s", hos[i].city);
        printf("Hospital ID: ");
        scanf("%d", &hos[i].id);
        printf("Available Beds: ");
        scanf("%d", &hos[i].beds);
        printf("Bed Price per Day: ");
        scanf("%d", &hos[i].bedPrice);
        printf("Rating (0-5): ");
        scanf("%f", &hos[i].ratings);
        printf("Number of Reviews: ");
        scanf("%d", &hos[i].reviews);
        printf("Hospital saved successfully!\n");
    }
    saveHospitalsToFile(hos, nhos);// save hospitals to file
}

void sortHospitalsById(struct hospital hos[],int nhos ){// sort hospitals by id
    for(int i=0;i<nhos-1;i++){// compare each id each time
        for(int j=i+1;j<nhos;j++){
            if(hos[i].id>hos[j].id){//low to High rank
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by ID!...\n");
        saveHospitalsToFile(hos, nhos);

}
void sortHospitalsByCity(struct hospital hos[],int nhos){//sort hospitals by city
    for(int i=0;i<nhos-1;i++){
        for(int j=i+1;j<nhos;j++){
            if(strcmp(hos[i].city,hos[j].city)>0){// swap if the alphabet is greater(returns 1)
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by City!...\n");
    saveHospitalsToFile(hos, nhos);

    
}
void sortHospitalsByBeds(struct hospital hos[],int nhos){//sort hospitals by beds availabe (high to low)
    for(int i=0;i<nhos-1;i++){// compare each beds each time
        for(int j=i+1;j<nhos;j++){// compare number of beds
            if(hos[i].beds<hos[j].beds){// sort hight to low
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by Beds!...\n");
    saveHospitalsToFile(hos, nhos);

    
}
void sortHospitalsByBedPrice(struct hospital hos[],int nhos){//sort hospitals by bed price (low to high)
    for(int i=0;i<nhos-1;i++){
        for(int j=i+1;j<nhos;j++){
            if(hos[i].bedPrice<hos[j].bedPrice){// sort higher to lower
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by Bed Price!...\n");
    saveHospitalsToFile(hos, nhos);

}
void sortHospitalsByName(struct hospital hos[],int nhos){
    for(int i=0;i<nhos-1;i++){
        for(int j=i+1;j<nhos;j++){
            if(strcmp(hos[i].name,hos[j].name)>0){// if name is greater then swap
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by Name!...\n");
        saveHospitalsToFile(hos, nhos);

}
void sortHospitalsByRating(struct hospital hos[],int nhos){// high to low
    for(int i=0;i<nhos-1;i++){
        for(int j=i+1;j<nhos;j++){
    // compare ratings, if they are equal compare reviewsto sort
            if((hos[i].ratings<hos[j].ratings)||(hos[i].ratings==hos[j].ratings&&hos[i].reviews<hos[j].reviews)){
                struct hospital temp=hos[i];
                hos[i]=hos[j];
                hos[j]=temp;
            }
        }
    }
    printf("\nHospitals are sorted by Rating!...\n");
        saveHospitalsToFile(hos, nhos);

}
void DisplayHospitals(struct hospital hos[],int nhos){//Display hospital to user
    printf("Sr. Hospital Name\t\t   City\t\t\tID   Beds  Bed Price  Rating  Reviews\n");
    for(int i=0;i<nhos;i++){
    printf("%-3d %-30s %-20s %-4d %-5d %-10d %-7.1f %-7d\n",
        i+1, hos[i].name, hos[i].city, hos[i].id,
        hos[i].beds, hos[i].bedPrice, hos[i].ratings, hos[i].reviews);
        
    }
}
void hospitalManagementSystem( struct hospital hos[], int nhos){//
    int choice;
    do {//Different options for Hospital Management
        printf("\n1. Add Hospitals");
        printf("\n2. Display Hospitals");
        printf("\n3. Sort by Beds");
        printf("\n4. Sort by Price");
        printf("\n5. Sort by Rating & Reviews");
        printf("\n6. Sort by ID");
        printf("\n7. Sort by City");
        printf("\n8. Sort by Name");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addHospitals(hos, nhos); break;
            case 2: DisplayHospitals(hos, nhos); break;
            case 3: sortHospitalsByBeds(hos, nhos); break;
            case 4: sortHospitalsByBedPrice(hos, nhos); break;
            case 5: sortHospitalsByRating(hos, nhos); break;
            case 6: sortHospitalsById(hos, nhos); break;
            case 7: sortHospitalsByCity(hos, nhos); break;
            case 8: sortHospitalsByName(hos, nhos); break;
            case 0: break;
            default: printf("Invalid choice!");
    }
} while(choice != 0);

}
void patientManagementSystem( struct patient pat[], int npat, struct hospital hos[], int nhos){
    int choice;
    do { //Different options for Patient Management
        printf("\n1. Add Patients");
        printf("\n2. Display Patients");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addPatients(pat, npat); break;
            case 2: DisplayPatients(pat, npat, hos, nhos); break;
            case 0: break;
            default: printf("Invalid choice!");
        }
    } while(choice != 0);
}
int main() {
    struct hospital hos[100]; // store data in array
    struct patient pat[100]; // store data in array

    int nhos = loadHospitalsFromFile(hos);// function returns prestored hospitals
    int npat = loadPatientsFromFile(pat);// function returns prestored patients

    int choice;
    printf("\n1. Hospital Management System");
    printf("\n2. Patient Management System");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch(choice) {
        case 1: {
            int n;
            printf("How many hospitals you want to add? ");
            scanf("%d", &n);
            addHospitals(hos + nhos, n);// hos + nhos moves after the existing hospitals
            nhos += n;// Increase the number of hospitals after update to store data in file 
            saveHospitalsToFile(hos, nhos);// write to file
            hospitalManagementSystem(hos, nhos);// Display options
            break;
        }

        case 2: {
            int m;
            printf("How many patients you want to add? ");
            scanf("%d", &m);
            addPatients(pat + npat, m);// pat + npat moves after the existing patients
            npat += m;// Increase the number of patients after update to store data in file
            savePatientsToFile(pat, npat);// write to file
            patientManagementSystem(pat, npat, hos, nhos);// Display options
            break;
        }

        default:
            printf("Invalid choice!");
    }

    return 0;
}

