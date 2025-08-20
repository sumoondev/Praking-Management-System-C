#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <Windows.h>
#include <conio.h>
struct vech_data 
{
    int vn;
    struct tm entry_time; 
};

struct vech_left 
{
    int vn;
    char in[50],out[50];
};

void printHorizontalLine(int length) 
{
    for (int i = 0; i < length; i++) {
        printf("-");
    }
    printf("\n");
}

void printCenteredText(const char *text, int width) 
{
    int padding = (width - strlen(text)) / 2;
    printf("%*s%s%*s\n", padding, "", text, padding, "");
}

float calculateParkingFee(time_t entryTime, time_t exitTime) 
{
    double diffInSeconds = difftime(exitTime, entryTime);
    double diffInHours = diffInSeconds / 3600.0;
    return diffInHours * 5;
}

void receipt(struct vech_data veh) 
{
    char vehicleNo[30];
    sprintf(vehicleNo, "%d", veh.vn);
    time_t exitTime = time(NULL);
    float parkingFee = calculateParkingFee(mktime(&veh.entry_time), exitTime);
    float diffHours = (parkingFee / 5); 
    char diff[20];
    sprintf(diff, "%.2f Hours", diffHours);

    int receiptWidth = 40;

    printHorizontalLine(receiptWidth);
    printf("|");
    printCenteredText("Receipt", receiptWidth - 2);
    printf("|");
    printHorizontalLine(receiptWidth);

    printf("|");
    printCenteredText("Vehicle Number:", receiptWidth - 2);
    printf("|");
    printf("\n|");
    printCenteredText(vehicleNo, receiptWidth - 2);
    printf("|");
    printHorizontalLine(receiptWidth);

    printf("|");
    printCenteredText("Parking Time:", receiptWidth - 2);
    printf("|");
    printf("\n|");
    printCenteredText(diff, receiptWidth - 2);
    printf("|");
    printHorizontalLine(receiptWidth);

    printf("|");
    printCenteredText("Parking Fee: Rs 5 per hr", receiptWidth - 2);
    printf("|");
    printf("\n|");
    char pf[50];
	sprintf(pf,"Rs.%.2f",parkingFee);
    printCenteredText(pf,receiptWidth - 2);
    printf("|\n");
    printHorizontalLine(receiptWidth);

    printf("|");
    printCenteredText("Entry Time:", receiptWidth - 2);
    printf("|");
    printf("\n|");
    printCenteredText(asctime(&veh.entry_time), receiptWidth - 2);
    printf("|");
    printHorizontalLine(receiptWidth);

    printf("|");
    printCenteredText("Exit Time:", receiptWidth - 2);
    printf("|");
    printf("\n|");
    printCenteredText(ctime(&exitTime), receiptWidth - 2); 
    printf("|");
    printHorizontalLine(receiptWidth);
}

void Vehicle_Entry() 
{
    system("cls");
    FILE *tt;
    tt = fopen("vech_left.txt", "a+");
    if (tt == NULL) {
        printf("Error Opening file");
        fclose(tt);
        exit(1);
    }
    int ps = 0;
    struct vech_data veh;
    time_t t = time(NULL);
    while (fread(&veh, sizeof(struct vech_data), 1, tt)) {
        ps++;
    }
    fclose(tt);
    printf("Parking spot left in the parking lot is %d out of 75 \n\n",75-ps);
    if (ps < 75) {
        printf("Vehicle Entry:\n\n");
        printf("Enter Vehicle number : ");
        int vn, cvn;
        scanf("%d", &vn);
        tt = fopen("vech_left.txt", "a+");
        while (fread(&veh, sizeof(struct vech_data), 1, tt)) {
            if (veh.vn == vn) {
                system("cls");
                printf("Invalid Vehicle no. :- \"The vehicle is already in the parking lot\"");
                Vehicle_Entry();
            }
        }
        fclose(tt);
        printf("Confirm Vehicle number : ");
        scanf("%d", &cvn);
        if (vn != cvn) {
            printf("Vehicle number confirmed didn't match...");
        } else {
            tt = fopen("vech_left.txt", "a+");
            if (tt == NULL) {
                printf("Error Opening file");
                fclose(tt);
                exit(1);
            }
            veh.vn = cvn;
            veh.entry_time = *localtime(&t);
            fwrite(&veh, sizeof(struct vech_data), 1, tt);
            fclose(tt);
        }
        sleep(3);
        system("cls");
        printf("Do u want to enter more enter 'Y': ");
        char cc;
        scanf(" %c", &cc);
        if (cc == 'Y' || cc == 'y') {
            Vehicle_Entry();
        } else {
            menu();
        }
    } else {
        system("cls");
        printf("***No parking spot is left***");
        sleep(3);
        system("cls");
        menu();
    }
}

void Vehicle_Exit() 
{
    system("cls");
    FILE *tt;
    struct vech_data veh;
    struct vech_left gh;
    
    tt = fopen("vech_left.txt", "r");
    if (tt == NULL) {
        printf("Error Opening file");
        fclose(tt);
        sleep(2);
        menu();
    }
    int vechno;
    printf("Enter vehicle number: ");
    scanf("%d", &vechno);
    while (fread(&veh, sizeof(struct vech_data), 1, tt)) {
        if (vechno == veh.vn) {
            fclose(tt);
            receipt(veh);
            gh.vn = veh.vn;
            strftime(gh.in, sizeof(gh.in), "%x - %I:%M%p", &veh.entry_time);
            time_t exit = time(NULL);
            struct tm wait = *localtime(&exit); 
            strftime(gh.out, sizeof(gh.out), "%x - %I:%M%p", &wait);
            FILE *out;
            out = fopen("out.txt", "a");
            fwrite(&gh,sizeof(struct vech_left),1,out);
            fclose(out);

            FILE *temp, *t11, *t12;
            t11 = fopen("vech_left.txt", "r");
            temp = fopen("temp.txt", "w");
            while (fread(&veh, sizeof(struct vech_data), 1, t11)) {
                if (veh.vn != gh.vn) {
                    fwrite(&veh, sizeof(struct vech_data), 1, temp);
                }
            }
            fclose(t11);
            fclose(temp);
            temp = fopen("temp.txt", "r");
            t12 = fopen("vech_left.txt", "w");
            while (fread(&veh, sizeof(struct vech_data), 1, temp)) {
                fwrite(&veh, sizeof(struct vech_data), 1, t12);
            }
            fclose(temp);
            fclose(t12);
            getch();
            menu();
        }
    }
    fclose(tt);
    printf("Vehicle Not Found\n");
    sleep(2);
    menu();
}

void Data_Check() 
{
    system("cls");
    int n;
    printf("Enter the respective number for required action\n\n\n");
    printf("Data Check:\n\n");
    printf("1) Vehicle left in Parking Lot\n2) Vehicles entered and left\n3) Exit\n\n");
    scanf("%d", &n);
    system("cls");
    switch (n) {
        case 1:
            vech_left();
            break;
        case 2:
            vech_leaves();
            break;
        case 3:
            main();
            break;
        default:
            system("cls");
            sleep(2);
            Data_Check();
    }
}

void vech_left() 
{
    FILE *tt;
    struct vech_data veh;
    tt = fopen("vech_left.txt", "r");
    if (tt == NULL) {
        printf("Error Opening file");
        fclose(tt);
        sleep(2);
        menu();
    }
    printf("Vehicle Entries:\n");
    printf("---------------\n");
    printf("Vehicle No.\tPrice yet\tEntry Time\n");
    printHorizontalLine(56);
    while (fread(&veh, sizeof(struct vech_data), 1, tt)) {
        time_t exitTime = time(NULL);
    	time_t ct = mktime(&veh.entry_time);
    	float parkingFee = calculateParkingFee(ct, exitTime);
        printf("%d\t\tRs.%.2f\t\t%s\t\n", veh.vn,parkingFee, asctime(&veh.entry_time));
    }
    fclose(tt);
    printf("\n");
    printf("Press any key to return to menu....");
    getch();
    menu();
}

void vech_leaves() 
{
    FILE *tt;
    struct vech_left gh;
    tt = fopen("out.txt", "r");
    if (tt == NULL) {
        printf("Error Opening file");
        fclose(tt);
        sleep(2);
        menu();
    }
    printf("Vehicle Entries:\n");
    printf("---------------\n");
    printf("Vehicle No.\tEntry Time\t\t\tExit Time\n");
    printHorizontalLine(70);
    while (fread(&gh,sizeof(struct vech_left),1,tt)) {
        printf("%d\t\t%s\t\t%s\n", gh.vn, gh.in, gh.out);
    }
    fclose(tt);
    printf("\n");
    printf("Press any key to return to menu....");
    getch();
    menu();
}

void menu() 
{
    system("cls");
    int n;
    printf("Enter the respective number for required action\n\n\n");
    printf("Menu:\n\n");
    printf("1) Vehicle Entry\n2) Vehicle exit\n3) Data Check\n4) Exit\n\n");
    scanf("%d", &n);

    switch (n) {
        case 1:
            Vehicle_Entry();
            break;
        case 2:
            Vehicle_Exit();
            break;
        case 3:
            Data_Check();
            break;
        case 4:
            break;
        default:
            system("cls");
            printf("Invalid Input \n");
            menu();
    }
    exit(1);
}

int main() {
	int i,j;
	for(i=0;i<5;i++)
	{
		system("cls");
		printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
		printf("\t\t\t");
		for(j=0;j<i;j++)
		{
			printf("       ");
		}
		printf("       ___  ___     ___  ___  ___  _____ ___  ___ _____\n");
			printf("\t\t\t");
		for(j=0;j<i;j++)
		{
			printf("       ");
		}
		printf("|\\  | |    |       |   ||   ||   |   |  |    |      |\n");
			printf("\t\t\t");
		for(j=0;j<i;j++)
		{
			printf("       ");
		}
		printf("| \\ | |    |---  - |--- |--- |   |   |  |--- |      |\n");
			printf("\t\t\t");
		for(j=0;j<i;j++)
		{
			printf("       ");
		}
		printf("|  \\| |___ |___    |    |  \\ |___| __|  |___ |___   |");
		sleep(1);	
		
	}
	sleep(2);
    menu();
}
