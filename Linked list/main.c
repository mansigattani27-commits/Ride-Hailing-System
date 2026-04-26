#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//STRUCTURES

typedef struct Driver 
{
    int d_ID;
    char name[50];
    int vehicle_type; // 0 cab, 1 bike
    int x, y;
    int status; // 0 free, 1 booked
    float total_earnings;
    struct Driver *next;
} Driver;

typedef struct Passenger 
{
    int p_ID;
    char name[50];
    char mobile[15];
    int frequency;
    struct Passenger *next;
} Passenger;

typedef struct Booking 
{
    int booking_id;
    int d_ID;
    int p_ID;
    int vehicle_type;
    float distance;
    float fare;
    struct Booking *next;
} Booking;

typedef struct PairCount 
{
    int d_ID, p_ID, count;
    struct PairCount *next;
} PairCount;

// GLOBAL VARIABLES

int bookingCounter = 1;

// FILE HANDLING

// Drivers File
void saveDrivers(Driver *head) 
{
    FILE *fp = fopen("drivers.txt", "w");
    if (fp == NULL) 
    {
        printf("Error opening drivers.txt\n");
        return;
    }
    while (head != NULL) 
    {
        fprintf(fp, "%d %s %d %d %d %d %.2f\n", head->d_ID, head->name, head->vehicle_type, head->x, head->y, head->status, head->total_earnings);
        head = head->next;
    }
    fclose(fp);
}

Driver* loadDrivers() 
{
    FILE *fp = fopen("drivers.txt", "r");
    if (fp == NULL) 
    {
        printf("No drivers data found\n");
        return NULL;
    }

    Driver *head = NULL, *temp = NULL;

    Driver *newNode = (Driver*)malloc(sizeof(Driver));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    while (fscanf(fp, "%d %49s %d %d %d %d %f", &newNode->d_ID, newNode->name, &newNode->vehicle_type, &newNode->x, &newNode->y, &newNode->status, &newNode->total_earnings) == 7)
    {
        newNode->next = NULL;

        if (head == NULL)
        {
            head = temp = newNode;
        }
        else
        {
            temp->next = newNode;
            temp = newNode;
        }

        newNode = (Driver*)malloc(sizeof(Driver));
        if (newNode == NULL)
        {
            printf("Memory allocation failed\n");
            fclose(fp);
            return head;   // return what we built so far
        }
    }
    free(newNode);  // free unused node after last failed read
    fclose(fp);
    return head;
}

// Passengers File
void savePassengers(Passenger *head) 
{
    FILE *fp = fopen("passengers.txt", "w");
    if (fp == NULL) 
    {
        printf("Error opening passengers.txt\n");
        return;
    }
    while (head != NULL) 
    {
        fprintf(fp, "%d %s %s %d\n", head->p_ID, head->name, head->mobile, head->frequency);
        head = head->next;
    }
    fclose(fp);
}

Passenger* loadPassengers() 
{
    FILE *fp = fopen("passengers.txt", "r");
    if (fp == NULL) 
    {
        printf("No passengers data found\n");
        return NULL;
    }

    Passenger *head = NULL, *temp = NULL;

    Passenger *newNode = (Passenger*)malloc(sizeof(Passenger));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    while (fscanf(fp, "%d %49s %14s %d", &newNode->p_ID, newNode->name, newNode->mobile, &newNode->frequency) == 4)
    {
        newNode->next = NULL;

        if (head == NULL)
        {
            head = temp = newNode;
        }
        else
        {
            temp->next = newNode;
            temp = newNode;
        }

        newNode = (Passenger*)malloc(sizeof(Passenger));
        if (newNode == NULL)
        {
            printf("Memory allocation failed\n");
            fclose(fp);
            return head;   // return what we built so far
        }
    }
    free(newNode);  // free unused node after last failed read
    fclose(fp);
    return head;
}

// Bookings File
void saveBookings(Booking *head) 
{
    FILE *fp = fopen("bookings.txt", "w");
    if (fp == NULL) 
    {
        printf("Error opening bookings.txt\n");
        return;
    }
    while (head != NULL) 
    {
        fprintf(fp, "%d %d %d %d %.2f %.2f\n", head->booking_id, head->d_ID, head->p_ID, head->vehicle_type, head->distance, head->fare);
        head = head->next;
    }
    fclose(fp);
}

Booking* loadBookings()
{
    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL) 
    {
        printf("No bookings data found\n");
        return NULL;
    }

    Booking *head = NULL, *temp = NULL;

    Booking *newNode = (Booking*)malloc(sizeof(Booking));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    while (fscanf(fp, "%d %d %d %d %f %f", &newNode->booking_id, &newNode->d_ID, &newNode->p_ID, &newNode->vehicle_type, &newNode->distance, &newNode->fare) == 6)
    {
        newNode->next = NULL;

        if (head == NULL)
        {
            head = temp = newNode;
        }
        else
        {
            temp->next = newNode;
            temp = newNode;
        }

        newNode = (Booking*)malloc(sizeof(Booking));
        if (newNode == NULL)
        {
            printf("Memory allocation failed\n");
            fclose(fp);
            return head;   // return what we built so far
        }
    }
    free(newNode);  // free unused node after last failed read
    fclose(fp);
    return head;
}

// HELPERS FUNCTIONS

void clearInputBuffer() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Distance 
float getDistance(int x1, int y1, int x2, int y2) 
{
    return sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
}

// Find Passenger
Passenger* findPassenger(Passenger *head, int id) 
{
    while (head != NULL) 
    {
        if (head->p_ID == id) 
            return head;
        head = head->next;
    }
    return NULL;
}

// Find Driver
Driver* findDriver(Driver *head, int id) 
{
    while (head != NULL) 
    {
        if (head->d_ID == id) 
            return head;
        head = head->next;
    }
    return NULL;
}

void recomputeDriverEarnings(Driver *dHead, Booking *bHead) 
{
    Driver *tempD = dHead;
    while (tempD != NULL) 
    {
        tempD->total_earnings = 0;
        tempD = tempD->next;
    }

    while (bHead != NULL) 
    {
        Driver *d = findDriver(dHead, bHead->d_ID);
        if (d != NULL) 
        {
            d->total_earnings += bHead->fare;
        }
        bHead = bHead->next;
    }
}

void updateBookingCounter(Booking *bHead) 
{
    int maxID = 0;

    while (bHead != NULL) 
    {
        if (bHead->booking_id > maxID)
            maxID = bHead->booking_id;

        bHead = bHead->next;
    }
    bookingCounter = maxID + 1;
}

void recomputeDriverStatus(Driver *dHead, Booking *bHead) 
{
    Driver *d = dHead;
    while (d != NULL) 
    {
        d->status = 0;
        d = d->next;
    }

    while (bHead != NULL) 
    {
        if (bHead->distance == 0) 
        { 
            Driver *dr = findDriver(dHead, bHead->d_ID);
            if (dr != NULL) 
                dr->status = 1;
        }
        bHead = bHead->next;
    }
}

// CORE FUNCTIONS

// 1. Add Driver
void addDriver(Driver **head, int id, char name[], int type, int x, int y) 
{
    Driver *t = *head;
    if (x < 0 || y < 0) 
    {
        printf("Invalid location\n");
        return;
    }
    if (type != 0 && type != 1) 
    {
        printf("Invalid vehicle type\n");
        return;
    }
    while (t != NULL) 
    {
        if (t->d_ID == id) 
        {
            printf("Driver exists\n");
            return;
        }
        t = t->next;
    }

    Driver *newNode = malloc(sizeof(Driver));
    if(newNode == NULL) 
    {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->d_ID = id;
    strcpy(newNode->name, name);
    newNode->vehicle_type = type;
    newNode->x = x;
    newNode->y = y;
    newNode->status = 0;
    newNode->total_earnings = 0;
    newNode->next = NULL;

    if (*head == NULL)
    {
        *head = newNode;
    }
    else 
    {
        Driver *temp = *head;
        while (temp->next != NULL) 
            temp = temp->next;
        temp->next = newNode;
    }
    saveDrivers(*head);
}

// 2. Add Passenger
void addPassenger(Passenger **head, int id, char name[], char mobile[]) 
{
    Passenger *temp = *head;

    while (temp != NULL) 
    {
        if (temp->p_ID == id || strcmp(temp->mobile, mobile) == 0) 
        {
            printf("Passenger already exists\n");
            return;
        }
        temp = temp->next;
    }

    Passenger *newNode = malloc(sizeof(Passenger));
    if(newNode == NULL) 
    {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->p_ID = id;
    strcpy(newNode->name, name);
    strcpy(newNode->mobile, mobile);
    newNode->frequency = 0;
    newNode->next = NULL;

    if (*head == NULL)
    { 
        *head = newNode;
    }
    else 
    {
        temp = *head;
        while (temp->next != NULL) 
            temp = temp->next;
        temp->next = newNode;
    }
    savePassengers(*head);
}

// 3. Find Nearest Vehicle
Driver* findNearestVehicle(Driver *head, int px, int py, int prefType) 
{
    Driver *nearest = NULL;
    float minDist = 999999;

    if (px < 0 || py < 0) 
    {
        printf("Invalid location\n");
        return NULL;
    }

    while (head != NULL) 
    {
        if (head->status == 0 && (prefType == -1 || head->vehicle_type == prefType)) 
        {
            float d = getDistance(px, py, head->x, head->y);

            if (d <= 5 && d < minDist) 
            {
                minDist = d;
                nearest = head;
            }
        }
        head = head->next;
    }
    return nearest;
}

// 4. Request Ride
int requestRide(Driver *dHead, Passenger *pHead, Booking **bHead,int p_id, int px, int py, int prefType) 
{
    if (px < 0 || py < 0) 
    {
        printf("Invalid location\n");
        return -1;
    }
    if(prefType != -1 && prefType != 0 && prefType != 1) 
    {
        printf("Invalid vehicle type preference\n");
        return -1;
    }
    Passenger *p = findPassenger(pHead, p_id);
    if (p == NULL) 
    {
        printf("Passenger not found\n");
        return -1;
    }

    Driver *d = findNearestVehicle(dHead, px, py, prefType);
    if (d == NULL) 
    {
        printf("No vehicle available within 5 km\n");
        return -1;
    }

    Booking *newB = malloc(sizeof(Booking));
    if (newB == NULL) 
    {
        printf("Memory allocation failed\n");
        return -1;
    }
    newB->booking_id = bookingCounter++;
    newB->d_ID = d->d_ID;
    newB->p_ID = p_id;
    newB->vehicle_type = d->vehicle_type;
    newB->distance = 0;
    newB->fare = 0;
    newB->next = NULL;

    d->status = 1;

    if (*bHead == NULL)
    {
        *bHead = newB;
    }
    else 
    {
        Booking *temp = *bHead;
        while (temp->next != NULL) 
            temp = temp->next;
        temp->next = newB;
    }

    printf("Ride booked. Booking ID = %d\n", newB->booking_id);
    saveBookings(*bHead);
    return newB->booking_id;
}

// 5. Complete Ride
void completeRide(Driver *dHead, Passenger *pHead, Booking *bHead, int booking_id, float dist) 
{
    Booking *b = bHead;
    while (b != NULL && b->booking_id != booking_id) 
        b = b->next;

    if (b == NULL) 
    {
        printf("Booking not found\n");
        return;
    }

    if (dist <= 0) 
    {
        printf("Invalid distance\n");
        return;
    }
    if (b->distance > 0)
    {
        printf("Ride already completed\n");
        return;
    }
    b->distance = dist;
    
    if(b->vehicle_type == 0) 
    {
        b->fare = dist * 10;
    } 
    else 
    {
        b->fare = dist * 5;
    }

    Driver *d = findDriver(dHead, b->d_ID);
    if (d!= NULL) 
    {
        d->total_earnings += b->fare;
        d->status = 0;
    }

    Passenger *p = findPassenger(pHead, b->p_ID);
    if (p!= NULL) 
        p->frequency++;

    printf("Ride completed. Fare = %.2f\n", b->fare);
    saveDrivers(dHead);
    savePassengers(pHead);
    saveBookings(bHead);
}

// 6. Calculate Driver Earnings
float calculateDriverEarnings(Driver *head, int id) 
{
    while (head != NULL) 
    {
        if (head->d_ID == id)
            return head->total_earnings;
        head = head->next;
    }
    return 0;
}

// 7. Display Top Drivers
void displayTopDrivers(Driver *head) 
{
    Driver *top[3] = {NULL, NULL, NULL};

    if(head == NULL) 
    {
        printf("No drivers available\n");
        return;
    }

    while (head != NULL) 
    {
        for (int i = 0; i < 3; i++) 
        {
            if (top[i] == NULL || head->total_earnings > top[i]->total_earnings) 
            {
                for (int j = 2; j > i; j--) 
                    top[j] = top[j-1];

                top[i] = head;
                break;
            }
        }
        head = head->next;
    }

    for (int i=0;i<3;i++)
        if (top[i])
            printf("%s %.2f\n", top[i]->name, top[i]->total_earnings);
}

// 8. Display Most Frequent Pair
void displayFrequentPairs(Driver *dHead, Passenger *pHead, Booking *bHead)
{
    PairCount *pairList = NULL;

    while (bHead != NULL ) 
    {
        PairCount *temp = pairList;
        int found = 0;

        while (temp != NULL) 
        {
            if (temp->d_ID == bHead->d_ID && temp->p_ID == bHead->p_ID) 
            {
                temp->count++;
                found = 1;
                break;
            }
            else
            {
                temp = temp->next;
            }
        }

        if (found == 0) 
        {
            PairCount *newNode = malloc(sizeof(PairCount));
            newNode->d_ID = bHead->d_ID;
            newNode->p_ID = bHead->p_ID;
            newNode->count = 1;
            newNode->next = pairList;
            pairList = newNode;
        }

        bHead = bHead->next;
    }

    if (pairList == NULL) 
    {
        printf("No bookings yet\n");
        return;
    }

    PairCount *max = pairList;
    PairCount *temp = pairList;

    while (temp != NULL) 
    {
        if (temp->count > max->count)
            max = temp;
        temp = temp->next;
    }

    if (max == NULL) 
    {
        printf("No bookings yet\n");
        return;
    }

    Driver *d = findDriver(dHead, max->d_ID);
    Passenger *p = findPassenger(pHead, max->p_ID);

    printf("\nMost Frequent Pair:\n");
    printf("Driver: %s, Passenger: %s, Trips: %d\n",
           d ? d->name : "Unknown",
           p ? p->name : "Unknown",
           max->count);

    while (pairList != NULL) 
    {
        temp = pairList;
        pairList = pairList->next;
        free(temp);
    }
}

// 9. Display Available Vehicles
void displayAvailableVehicles(Driver *head) 
{
    while (head != NULL) 
    {
        if (head->status == 0) 
        {
            printf("%d %s (%s) Location(%d,%d)\n", head->d_ID, head->name, 
                head->vehicle_type ? "Bike" : "Cab", 
                head->x, head->y);
        }
        head = head->next;
    }
}

// 10. Update Location
void updateDriverLocation(Driver *head, int id, int x, int y) 
{
    Driver *originalHead = head;
    while (head != NULL) 
    {
        if (head->d_ID == id) 
        {
            head->x = x;
            head->y = y;
            saveDrivers(originalHead);
            return;
        }
        head = head->next;
    }
}

// 11. Delete Driver
void deleteDriver(Driver **head, int id) 
{
    Driver *temp = *head, *prev = NULL;

    while (temp != NULL && temp->d_ID != id) 
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) 
        return;

    if (temp->status == 1) 
    {
        printf("Driver busy\n");
        return;
    }

    if (prev == NULL) 
        *head = temp->next;
    else 
        prev->next = temp->next;

    free(temp);
    saveDrivers(*head);
}

// 12. Display Booking History
void displayBookingHistory(Booking *head) 
{
    while (head != NULL) 
    {
        printf("ID:%d D:%d P:%d Dist:%.2f Fare:%.2f\n", head->booking_id, head->d_ID, head->p_ID, head->distance, head->fare);
        head = head->next;
    }
}

// MAIN FUNCTION

int main() 
{
    printf("Welcome to Ride-Sharing App\n");
    Driver *dHead = loadDrivers();
    Passenger *pHead = loadPassengers();
    Booking *bHead = loadBookings();
    recomputeDriverEarnings(dHead, bHead);
    updateBookingCounter(bHead);
    recomputeDriverStatus(dHead, bHead);

    int choice;
    int running = 1;

    while (running == 1) 
    {
        printf("1.Add Driver\n2.Add Passenger\n3.Request Ride\n4.Complete Ride\n5.Top Drivers\n6.Frequent Pair\n7.Available Vehicles\n8.Booking History\n9.Delete Driver\n10.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            clearInputBuffer();
            continue;
        }
        if (choice == 1) 
        {
            int id, type, x, y;
            char name[50];
            printf("Enter id name type(0 cab/1 bike) x y: ");
            scanf("%d %s %d %d %d", &id, name, &type, &x, &y);
            clearInputBuffer();
            addDriver(&dHead, id, name, type, x, y);
        }

        else if (choice == 2) 
        {
            int id;
            char name[50], mobile[15];
            printf("Enter id name mobile: ");
            scanf("%d %s %s", &id, name, mobile);
            clearInputBuffer();
            addPassenger(&pHead, id, name, mobile);
        }

        else if (choice == 3) 
        {
            int id, x, y, type;
            printf("Enter p_id x y prefType(-1 any,0 cab,1 bike): ");
            scanf("%d %d %d %d", &id, &x, &y, &type);
            clearInputBuffer();
            requestRide(dHead, pHead, &bHead, id, x, y, type);
        }

        else if (choice == 4) 
        {
            int id;
            float dist;
            printf("Enter booking id and distance: ");
            scanf("%d %f", &id, &dist);
            clearInputBuffer();
            completeRide(dHead, pHead, bHead, id, dist);
        }

        else if (choice == 5)
            displayTopDrivers(dHead);

        else if (choice == 6)
            displayFrequentPairs(dHead, pHead, bHead);

        else if (choice == 7)
            displayAvailableVehicles(dHead);

        else if (choice == 8)
            displayBookingHistory(bHead);

        else if(choice == 9) 
        {
            int id;
            printf("Enter driver id to delete: ");
            scanf("%d", &id);
            clearInputBuffer();
            deleteDriver(&dHead, id);
        }

        else if (choice == 10)
            running = 0;

        else
            printf("Invalid choice\n");
    }

    saveDrivers(dHead);
    savePassengers(pHead);
    saveBookings(bHead);

    Driver *d;
    while (dHead)
    {
        d = dHead;
        dHead = dHead->next;
        free(d);
    }

    Passenger *p;
    while (pHead)
    {
        p = pHead;
        pHead = pHead->next;
        free(p);
    }

    Booking *b;
    while (bHead)
    {
        b = bHead;
        bHead = bHead->next;
        free(b);
    }

    return 0;
}