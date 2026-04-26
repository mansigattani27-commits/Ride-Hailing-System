#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define ORDER 4
#define DRIVER_FILE "drivers.txt"
#define PASSENGER_FILE "passengers.txt"
#define BOOKING_FILE "bookings.txt"

// Data Structures

typedef struct Location
{
    int x, y;
} Location;

typedef struct Driver 
{
    int d_id;
    char name[50];
    int vehicle_type;
    Location loc;
    int status;
    float earnings;
} Driver;

typedef struct Passenger 
{
    int p_id;
    char name[50];
    char mobile[20];
    int frequency;
} Passenger;

typedef struct Booking 
{
    int booking_id;
    int d_id;
    int p_id;
    int vehicle_type;
    float distance;
    float fare;
} Booking;

int static bookingCounter = 1;

// B+ Tree Node Structure

typedef struct BPTreeNode 
{
    int keys[ORDER];
    void* ptrs[ORDER+1];
    struct BPTreeNode* parent;
    struct BPTreeNode* next;
    int isLeaf;
    int numKeys;
} BPTreeNode;

BPTreeNode *driverRoot=NULL, *passengerRoot=NULL, *bookingRoot=NULL;

// B+ Tree Functions

// Create a new node
BPTreeNode* createNode(int isLeaf)
{
    BPTreeNode* node = (BPTreeNode*)malloc(sizeof(BPTreeNode));
    if (node == NULL) 
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    node->isLeaf = isLeaf;
    node->numKeys = 0;
    node->parent = NULL;
    node->next = NULL;
    
    // Initialize all arrays to zero/NULL
    for (int i = 0; i < ORDER; i++) 
    {
        node->keys[i] = 0;
    }
    for (int i = 0; i <= ORDER; i++) 
    {
        node->ptrs[i] = NULL;
    }
    
    return node;
}

// Find the leaf node
BPTreeNode* findLeaf(BPTreeNode* root, int key)
{
    if (root == NULL) return NULL;

    while (root != NULL && !root->isLeaf)
    {
        int i = 0;
        while (i < root->numKeys && key >= root->keys[i])
            i++;

        if (root->ptrs[i] == NULL)
            return NULL;

        root = (BPTreeNode*)root->ptrs[i];
    }
    return root;
}

// Search for a key in tree
void* searchInTree(BPTreeNode* root, int key)
{
    if (root == NULL) 
    {
        return NULL;
    }
    
    BPTreeNode* leaf = findLeaf(root, key);
    if (leaf == NULL) 
    {
        return NULL;
    }
    
    for (int i = 0; i < leaf->numKeys; i++)
    {
        if (leaf->keys[i] == key)
        {
            return leaf->ptrs[i];
        }
    }
    
    return NULL;
}

// Get the leftmost leaf node
BPTreeNode* getLeftmostLeaf(BPTreeNode* root)
{   
    if (root == NULL) 
    {
        printf("Root is NULL\n");
        return NULL;
    }
    
    BPTreeNode* current = root;
    while (!current->isLeaf)
    {
        current = (BPTreeNode*)current->ptrs[0];
        if (current == NULL) 
        {
            return NULL;
        }
    }
    return current;
}

// Count total number of records in the tree
int countRecords(BPTreeNode* root)
{
    if (root == NULL) 
        return 0;
    
    BPTreeNode* leaf = getLeftmostLeaf(root);
    int count = 0;
    
    while (leaf != NULL)
    {
        count += leaf->numKeys;
        leaf = leaf->next;
    }
    return count;
}

// Collect all records into an array
void collectRecords(BPTreeNode* root, void** arr, int* index)
{
    if (root == NULL) 
        return;
    
    BPTreeNode* leaf = getLeftmostLeaf(root);
    
    while (leaf != NULL)
    {
        for (int i = 0; i < leaf->numKeys; i++)
        {
            arr[(*index)++] = leaf->ptrs[i];
        }
        leaf = leaf->next;
    }
}

// INSERTION

void insertIntoLeaf(BPTreeNode* leaf,int key,void* ptr)
{
    int i;
    for(i=leaf->numKeys-1;i>=0 && leaf->keys[i]>key;i--)
    {
        leaf->keys[i+1]=leaf->keys[i];
        leaf->ptrs[i+1]=leaf->ptrs[i];
    }
    leaf->keys[i+1]=key;
    leaf->ptrs[i+1]=ptr;
    leaf->numKeys++;
}

BPTreeNode* splitLeaf(BPTreeNode* leaf, int key, void* ptr, int* newKey)
{
    int tempKeys[ORDER + 1];
    void* tempPtrs[ORDER + 1];
    
    for (int i = 0; i < ORDER + 1; i++) 
    {
        tempKeys[i] = 0;
        tempPtrs[i] = NULL;
    }
    
    for (int i = 0; i < leaf->numKeys; i++) 
    {
        tempKeys[i] = leaf->keys[i];
        tempPtrs[i] = leaf->ptrs[i];
    }
    
    int pos = leaf->numKeys;
    for (int i = 0; i < leaf->numKeys; i++) 
    {
        if (tempKeys[i] > key) 
        {
            pos = i;
            break;
        }
    }
    for (int i = leaf->numKeys; i > pos; i--) 
    {
        tempKeys[i] = tempKeys[i - 1];
        tempPtrs[i] = tempPtrs[i - 1];
    }
    
    tempKeys[pos] = key;
    tempPtrs[pos] = ptr;
    
    int splitPoint = (ORDER + 1) / 2;
    *newKey = tempKeys[splitPoint];
    
    leaf->numKeys = 0;
    for (int i = 0; i < splitPoint; i++) {
        leaf->keys[i] = tempKeys[i];
        leaf->ptrs[i] = tempPtrs[i];
        leaf->numKeys++;
    }

    BPTreeNode* newLeaf = createNode(1);
    
    for (int i = splitPoint, j = 0; i < ORDER + 1; i++, j++) {
        newLeaf->keys[j] = tempKeys[i];
        newLeaf->ptrs[j] = tempPtrs[i];
        newLeaf->numKeys++;
    }
    
    newLeaf->next = leaf->next;
    leaf->next = newLeaf;
    newLeaf->parent = leaf->parent;
    
    return newLeaf;
}

BPTreeNode* insertIntoParent(BPTreeNode* root, BPTreeNode* left, int key, BPTreeNode* right)
{
    BPTreeNode* parent = left->parent;
    
    if (parent == NULL) 
    {
        parent = createNode(0);
        parent->keys[0] = key;
        parent->ptrs[0] = left;
        parent->ptrs[1] = right;
        parent->numKeys = 1;
        left->parent = parent;
        right->parent = parent;
        return parent;
    }
    
    int pos = parent->numKeys;
    for (int i = 0; i < parent->numKeys; i++) 
    {
        if (parent->keys[i] > key) 
        {
            pos = i;
            break;
        }
    }
    
    for (int i = parent->numKeys; i > pos; i--)
    {
        parent->keys[i] = parent->keys[i - 1];
    }
    for (int i = parent->numKeys + 1; i > pos + 1; i--)
    {
        parent->ptrs[i] = parent->ptrs[i - 1];
    }
    
    parent->keys[pos] = key;
    parent->ptrs[pos + 1] = right;
    parent->numKeys++;
    right->parent = parent;
    
    if (parent->numKeys < ORDER) 
    {
        return root;
    }
    
    int splitPoint = ORDER / 2;
    int newInternalKey = parent->keys[splitPoint];
    
    BPTreeNode* newInternal = createNode(0);
    
    for (int i = splitPoint + 1, j = 0; i < parent->numKeys; i++, j++) 
    {
        newInternal->keys[j] = parent->keys[i];
        newInternal->ptrs[j] = parent->ptrs[i];
        newInternal->numKeys++;
    }
    newInternal->ptrs[newInternal->numKeys] = parent->ptrs[parent->numKeys];
    
    parent->numKeys = splitPoint;
    parent->ptrs[splitPoint + 1] = NULL;
    
    for (int i = 0; i <= newInternal->numKeys; i++) 
    {
        if (newInternal->ptrs[i] != NULL) 
        {
            ((BPTreeNode*)newInternal->ptrs[i])->parent = newInternal;
        }
    }
    
    return insertIntoParent(root, parent, newInternalKey, newInternal);
}

BPTreeNode* insert(BPTreeNode* root,int key,void* ptr)
{
    if(root ==NULL)
    {
        root = createNode(1);
        root->keys[0] = key;
        root->ptrs[0] = ptr;
        root->numKeys = 1;
        return root;
    }

    BPTreeNode* leaf = findLeaf(root,key);

    if(leaf->numKeys < ORDER)
    {
        insertIntoLeaf(leaf,key,ptr);
        return root;
    }

    int splitKey;
    BPTreeNode* newLeaf = splitLeaf(leaf,key,ptr,&splitKey);

    return insertIntoParent(root, leaf, splitKey, newLeaf);
}

// DELETION

int getKeyIndex(BPTreeNode* node, int key)
{
    for(int i=0;i<node->numKeys;i++)
        if(node->keys[i]==key) return i;
    return -1;
}

void removeFromLeaf(BPTreeNode* leaf, int key)
{
    int idx = getKeyIndex(leaf, key);
    if(idx==-1) 
        return;

    for(int i=idx;i<leaf->numKeys-1;i++)
    {
        leaf->keys[i]=leaf->keys[i+1];
        leaf->ptrs[i]=leaf->ptrs[i+1];
    }
    leaf->numKeys--;
}

BPTreeNode* getLeftSibling(BPTreeNode* node)
{
    BPTreeNode* parent = node->parent;
    if(parent == NULL) 
        return NULL;

    for(int i=0;i<=parent->numKeys;i++)
    {
        if(parent->ptrs[i]==node && i>0)
            return parent->ptrs[i-1];
    }
    return NULL;
}

BPTreeNode* getRightSibling(BPTreeNode* node)
{
    BPTreeNode* parent = node->parent;
    if(parent == NULL) 
        return NULL;

    for(int i=0;i<=parent->numKeys;i++)
    {
        if(parent->ptrs[i]==node && i<parent->numKeys)
            return parent->ptrs[i+1];
    }
    return NULL;
}

void borrowFromLeft(BPTreeNode* node, BPTreeNode* left)
{
    for(int i=node->numKeys;i>0;i--)
    {
        node->keys[i]=node->keys[i-1];
        node->ptrs[i]=node->ptrs[i-1];
    }

    node->keys[0]=left->keys[left->numKeys-1];
    node->ptrs[0]=left->ptrs[left->numKeys-1];

    node->numKeys++;
    left->numKeys--;
}

void borrowFromRight(BPTreeNode* node, BPTreeNode* right)
{
    node->keys[node->numKeys]=right->keys[0];
    node->ptrs[node->numKeys]=right->ptrs[0];
    node->numKeys++;

    for(int i=0;i<right->numKeys-1;i++)
    {
        right->keys[i]=right->keys[i+1];
        right->ptrs[i]=right->ptrs[i+1];
    }

    right->numKeys--;
}

void mergeNodes(BPTreeNode* left, BPTreeNode* right)
{
    for(int i=0;i<right->numKeys;i++)
    {
        left->keys[left->numKeys+i]=right->keys[i];
        left->ptrs[left->numKeys+i]=right->ptrs[i];
    }

    left->numKeys += right->numKeys;
    left->next = right->next;

    free(right);
}

void removeFromParent(BPTreeNode** root, BPTreeNode* parent, BPTreeNode* node)
{
    if(parent == NULL) 
        return;

    int i;
    for(i=0;i<=parent->numKeys;i++)
    {
        if(parent->ptrs[i]==node) 
            break;
    }

    for(int j=i;j<parent->numKeys;j++)
    {
        parent->keys[j]=parent->keys[j+1];
        parent->ptrs[j]=parent->ptrs[j+1];
    }

    parent->ptrs[parent->numKeys] = parent->ptrs[parent->numKeys+1];
    parent->numKeys--;

    if(parent == *root && parent->numKeys == 0)
    {
        *root = parent->ptrs[0];
        if(*root != NULL) 
            (*root)->parent = NULL;
        free(parent);
    }
}

void deleteKey(BPTreeNode** root, int key)
{
    if((*root == NULL)) 
        return;

    BPTreeNode* leaf = findLeaf(*root, key);
    if(leaf == NULL) 
        return;

    int idx = getKeyIndex(leaf, key);
    if(idx==-1) 
        return;

    removeFromLeaf(leaf, key);

    int minKeys = (ORDER)/2;

    if(leaf == *root)
    {
        if(leaf->numKeys==0)
        {
            free(leaf);
            *root = NULL;
        }
        return;
    }

    if(leaf->numKeys >= minKeys) 
        return;

    BPTreeNode* left = getLeftSibling(leaf);
    BPTreeNode* right = getRightSibling(leaf);

    if(left && left->numKeys > minKeys)
    {
        borrowFromLeft(leaf,left);
        return;
    }

    if(right && right->numKeys > minKeys)
    {
        borrowFromRight(leaf,right);
        return;
    }

    if(left)
    {
        mergeNodes(left,leaf);
        removeFromParent(root,leaf->parent,leaf);
    }

    else if(right)
    {
        mergeNodes(leaf,right);
        removeFromParent(root,right->parent,right);
    }
}

// File Handling

void saveDrivers()
{
    FILE* f=fopen(DRIVER_FILE,"w");
    if(f == NULL)
    {
        printf("Error opening driver file for writing\n");
        return;
    }

    BPTreeNode* leaf=driverRoot;
    if(leaf == NULL)
    {
        fclose(f); 
        return; 
    }

    while(leaf->isLeaf == 0) 
        leaf=leaf->ptrs[0];

    while(leaf != NULL)
    {
        for(int i=0;i<leaf->numKeys;i++)
        {
            Driver* d=leaf->ptrs[i];
            fprintf(f,"%d %s %d %d %d %d %.2f\n", d->d_id, d->name, d->vehicle_type, d->loc.x, d->loc.y, d->status, d->earnings);
        }
        leaf=leaf->next;
    }
    fclose(f);
}

void savePassengers()
{
    FILE* f=fopen(PASSENGER_FILE,"w");
    if(f == NULL)
    {
        printf("Error opening passenger file for writing\n");
        return;
    }

    BPTreeNode* leaf=passengerRoot;
    if(leaf == NULL)
    {
        fclose(f);
        return;
    }

    while(leaf->isLeaf == 0) 
        leaf=leaf->ptrs[0];

    while(leaf != NULL)
    {
        for(int i=0;i<leaf->numKeys;i++)
        {
            Passenger* p=leaf->ptrs[i];
            fprintf(f,"%d %s %s %d\n", p->p_id, p->name, p->mobile, p->frequency);
        }
        leaf=leaf->next;
    }
    fclose(f);
}

void saveBookings()
{
    FILE* f=fopen(BOOKING_FILE,"w");
    if(f == NULL)
    {
        printf("Error opening booking file for writing\n");
        return;
    }

    BPTreeNode* leaf=bookingRoot;
    if(leaf == NULL)
    {
        fclose(f);
        return;
    }

    while(leaf->isLeaf == 0) 
        leaf=leaf->ptrs[0];

    while(leaf != NULL)
    {
        for(int i=0;i<leaf->numKeys;i++)
        {
            Booking* b=leaf->ptrs[i];
            fprintf(f,"%d %d %d %d %.2f %.2f\n", b->booking_id, b->d_id, b->p_id, b->vehicle_type, b->distance, b->fare);
        }
        leaf=leaf->next;
    }
    fclose(f);
}

// Loading Data

void loadDrivers()
{
    FILE* f = fopen(DRIVER_FILE, "r");
    if (f == NULL) return;

    Driver temp;

    while (fscanf(f, "%d %49s %d %d %d %d %f", &temp.d_id, temp.name, &temp.vehicle_type, &temp.loc.x, &temp.loc.y, &temp.status, &temp.earnings) == 7)
    {
        Driver* d = (Driver*)malloc(sizeof(Driver));
        if(d == NULL)
        {
            printf("Memory not allocated");
            return;
        }

        *d = temp;
        driverRoot = insert(driverRoot, d->d_id, d);
    }

    fclose(f);
}

void loadPassengers()
{
    FILE* f = fopen(PASSENGER_FILE, "r");
    if (f == NULL) return;

    Passenger temp;

    while (fscanf(f, "%d %49s %19s %d", &temp.p_id, &temp.name, &temp.mobile, &temp.frequency) == 4)
    {
        Passenger* p = (Passenger*)malloc(sizeof(Passenger));
        if (p == NULL)
        {
            printf("Memory not allocated");
            return;
        }

        *p = temp;
        passengerRoot = insert(passengerRoot, p->p_id, p);
    }

    fclose(f);
}

void loadBookings()
{
    FILE* f = fopen(BOOKING_FILE, "r");
    if (f == NULL) return;

    Booking temp;
    int maxID = 0;

    while (fscanf(f, "%d %d %d %d %f %f", &temp.booking_id, &temp.d_id, &temp.p_id, &temp.vehicle_type, &temp.distance, &temp.fare) == 6)
    {
        Booking* b = (Booking*)malloc(sizeof(Booking));
        if(b == NULL)
        {
            printf("Memory not allocated");
            return;
        }
        *b = temp;
        bookingRoot = insert(bookingRoot, b->booking_id, b);

        if (b->booking_id > maxID)
            maxID = b->booking_id;
    }

    bookingCounter = maxID + 1;
    fclose(f);
}

// Helper Functions

float distanceCalc(int x1,int y1,int x2,int y2)
{
    return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}

void clearInputBuffer() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Core Functions

// 1. Add Driver
void addDriver(int id,char name[],int type,int x,int y)
{
    if (searchInTree(driverRoot, id) != NULL)
    {
        printf("Driver with ID %d already exists.\n", id);
        return;
    }
    if(x<0 || y<0) 
        return;
    if(type!=0 && type!=1) 
        return;

    Driver* d=malloc(sizeof(Driver));
    if(d == NULL) 
    {
        printf("Memory allocation failed for driver\n");
        return;
    }
    d->d_id=id;
    strcpy(d->name,name);
    d->vehicle_type=type;
    d->loc.x=x; 
    d->loc.y=y;
    d->status=0;
    d->earnings=0;

    driverRoot=insert(driverRoot,id,d);

    saveDrivers();
}

// 2. Add Passenger
void addPassenger(int id,char name[],char mobile[])
{
    if(searchInTree(passengerRoot,id) != NULL) 
    {
        printf("Passenger with ID %d already exists.\n", id);
        return;
    }

    Passenger* p=malloc(sizeof(Passenger));
    p->p_id=id;
    strcpy(p->name,name);
    strcpy(p->mobile,mobile);
    p->frequency=0;

    passengerRoot=insert(passengerRoot,id,p);

    savePassengers();
}

// 3. Request Ride
Driver* findNearestVehicle(int px, int py, int prefType)
{
    if(px<0 || py<0) 
        return NULL;
    if(prefType!=0 && prefType!=1 && prefType!=-1) 
        return NULL;
    if(driverRoot == NULL)
        return NULL;

    BPTreeNode* leaf=driverRoot;
    while (leaf != NULL && !leaf->isLeaf)
        leaf = (BPTreeNode*)leaf->ptrs[0];

    Driver* best=NULL;
    float min=1e9;

    while(leaf != NULL)
    {
        for(int i=0;i<leaf->numKeys;i++)
        {
            Driver* d=leaf->ptrs[i];

            if(d->status==0 &&
              (prefType==-1 || d->vehicle_type==prefType))
              {
                float dist=distanceCalc(px,py,d->loc.x,d->loc.y);
                if(dist<=5 && dist<min)
                {
                    min=dist;
                    best=d;
                }
            }
        }
        leaf=leaf->next;
    }
    return best;
}

// 4. Request Ride
int requestRide(int p_id, int px, int py, int prefType)
{
    if(px<0 || py<0) 
        return -1;
    if(prefType!=0 && prefType!=1 && prefType!=-1)
        return -1;
    Passenger* p=searchInTree(passengerRoot,p_id);
    if(p == NULL)
    {
        printf("Passenger not found\n");
        return -1;
    }

    Driver* d=findNearestVehicle(px,py,prefType);
    if(d == NULL) 
    {
        printf("No vehicles available\n");
        return -1;
    }

    Booking* b=malloc(sizeof(Booking));

    b->booking_id=bookingCounter++;
    b->d_id=d->d_id;
    b->p_id=p_id;
    b->vehicle_type=d->vehicle_type;
    b->distance=0;
    b->fare=0;

    d->status=1;

    bookingRoot=insert(bookingRoot,b->booking_id,b);

    saveBookings();

    return b->booking_id;
}

// 5. Complete Ride
void completeRide(int booking_id, float distance)
{
    Booking* b=searchInTree(bookingRoot,booking_id);
    if(b == NULL) 
        return;
    if(distance<0) 
        return;

    b->distance=distance;
    if(b->vehicle_type==0)
    {
        b->fare=distance*10;
    }
    else
    {
        b->fare=distance*5;
    }

    Driver* d=searchInTree(driverRoot,b->d_id);
    if(d == NULL) 
        return;
    Passenger* p=searchInTree(passengerRoot,b->p_id);

    d->earnings+=b->fare;
    d->status=0;
    p->frequency++;

    saveBookings();
}

// 6. Calculate Driver Earnings
float calculateDriverEarnings(Driver*driverRoot, int d_id)
{
    float sum=0;

    BPTreeNode* leaf=bookingRoot;
    if(leaf == NULL) 
        return 0;

    while(leaf->isLeaf == 0) 
        leaf=leaf->ptrs[0];

    while(leaf != NULL)
    {
        for(int i=0;i<leaf->numKeys;i++)
        {
            Booking* b=leaf->ptrs[i];
            if(b->d_id==d_id)
                sum+=b->fare;
        }
        leaf=leaf->next;
    }
    return sum;
}

// 7. Display Top Drivers
void displayTopDrivers()
{
    if(driverRoot == NULL) 
    {
        printf("No drivers found.\n");
        return;
    }

    BPTreeNode* leaf = getLeftmostLeaf(driverRoot);
    if(leaf == NULL)
    {
        printf("No driver data found.\n");
        return;
    }
    
    int count = 0;
    BPTreeNode* temp = leaf;
    while(temp != NULL)
    {
        count += temp->numKeys;
        temp = temp->next;
    }
    
    if(count == 0)
    {
        printf("No drivers found.\n");
        return;
    }
    
    Driver** arr = (Driver**)malloc(sizeof(Driver*) * count);
    if(arr == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    
    int idx = 0;
    leaf = getLeftmostLeaf(driverRoot);
    
    while(leaf != NULL)
    {
        for(int i = 0; i < leaf->numKeys; i++)
        {
            arr[idx++] = (Driver*)leaf->ptrs[i];
        }
        leaf = leaf->next;
    }
    
    // Bubble sort by earnings
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = i + 1; j < count; j++)
        {
            if(arr[j]->earnings > arr[i]->earnings)
            {
                Driver* temp2 = arr[i];
                arr[i] = arr[j];
                arr[j] = temp2;
            }
        }
    }

    printf("\nTop 3 Drivers:\n");
    int displayCount = (count < 3) ? count : 3;
    for(int i = 0; i < displayCount; i++)
    {
        printf("%d. %s (ID: %d) - %.2f\n", i+1, arr[i]->name, arr[i]->d_id, arr[i]->earnings);
    }
    
    if(count < 3)
    {
        printf("(Only %d driver(s) available)\n", count);
    }
    
    free(arr);
}

// 8. Display Frequent Pairs
void displayFrequentPairs()
{
    printf("Most Frequent Pair:\n");
    
    FILE* f = fopen(BOOKING_FILE, "r");
    if (f == NULL) 
    {
        printf("No bookings file found or no bookings exist.\n");
        printf("Please add some rides first.\n");
        return;
    }
    
    struct Pair 
    {
        int d_id;
        int p_id;
        int count;
    } pairs[500];
    int pairCount = 0;
    
    Booking b;
    
    while (fscanf(f, "%d %d %d %d %f %f", &b.booking_id, &b.d_id, &b.p_id, &b.vehicle_type, &b.distance, &b.fare) == 6) 
    {
        if (b.distance > 0) 
        {
            int found = 0;
            for (int i = 0; i < pairCount; i++) 
            {
                if (pairs[i].d_id == b.d_id && pairs[i].p_id == b.p_id) 
                {
                    pairs[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found && pairCount < 500) 
            {
                pairs[pairCount].d_id = b.d_id;
                pairs[pairCount].p_id = b.p_id;
                pairs[pairCount].count = 1;
                pairCount++;
            }
        }
    }
    fclose(f);
    
    if (pairCount == 0) 
    {
        printf("\nNo completed rides found.\n");
        printf("Please complete some rides first using option 4.\n");
        return;
    }

    int maxCount = 0;
    int maxIndex = -1;
    
    for (int i = 0; i < pairCount; i++) 
    {
        if (pairs[i].count > maxCount) 
        {
            maxCount = pairs[i].count;
            maxIndex = i;
        }
    }
    printf("Most Frequent Pair:\n");
    printf("  Driver ID:    %d\n", pairs[maxIndex].d_id);
    printf("  Passenger ID: %d\n", pairs[maxIndex].p_id);
    printf("  Rides Together: %d\n", maxCount);
    
    Driver* d = (Driver*)searchInTree(driverRoot, pairs[maxIndex].d_id);
    if (d != NULL && d->name[0] != '\0') 
    {
        printf("  Driver name: %s\n", d->name);
    } 
    else 
    {
        printf("  Driver name: Unknown\n");
    }
    
    Passenger* p = (Passenger*)searchInTree(passengerRoot, pairs[maxIndex].p_id);
    if (p != NULL && p->name[0] != '\0') 
    {
        printf("  Passenger Name: %s\n", p->name);
    } 
    else 
    {
        printf("  Passenger name: Unknown\n");
    }
}

// 9. Display Available Vehicles
void displayAvailableVehicles()
{
    if(driverRoot == NULL) 
    {
        printf("No drivers in the system.\n");
        return;
    }

    BPTreeNode* leaf = getLeftmostLeaf(driverRoot);
    
    if(leaf == NULL)
    {
        printf("No driver data found.\n");
        return;
    }

    int found = 0;
    int totalDrivers = 0;
    
    printf("\nAvailable Vehicles:\n");
    
    while(leaf != NULL)
    {
        for(int i = 0; i < leaf->numKeys; i++)
        {
            Driver* d = (Driver*)leaf->ptrs[i];
            totalDrivers++;
            if(d->status == 0)
            {
                printf("ID: %d | Name: %s | Type: %s | Location: [%d,%d]\n",
                    d->d_id, d->name,
                    d->vehicle_type == 0 ? "Cab" : "Bike",
                    d->loc.x, d->loc.y);
                found = 1;
            }
        }
        leaf = leaf->next;
    }
    
    printf("Total drivers in system: %d\n", totalDrivers);
    
    if(found == 0)
    {
        printf("No available vehicles at the moment.\n");
    }
}

// 10. Update Driver Location
void updateDriverLocation(int id,int x,int y)
{
    if(driverRoot == NULL) 
        return;
    if(searchInTree(driverRoot,id) == NULL) 
        return;
    if(x<0 || y<0) 
        return;
    Driver* d=searchInTree(driverRoot,id);
    if(d == NULL || d->status==1) 
        return;

    d->loc.x=x;
    d->loc.y=y;

    saveDrivers();
}

// 11. Delete Driver
void deleteDriver(int id) 
{
    Driver* d = searchInTree(driverRoot, id);

    if (d == NULL) 
    {
        printf("Driver not found\n");
        return;
    }

    if (d->status == 1) 
    {
        printf("Driver is booked, cannot delete\n");
        return;
    }
    
    deleteKey(&driverRoot, id); 
    printf("Driver %d deleted successfully.\n", id);

    saveDrivers();
}

// 12. Display Booking History
void displayBookingHistory()
{
    printf("BOOKING HISTORY\n");
    
    FILE* f = fopen(BOOKING_FILE, "r");
    if (f == NULL) 
    {
        printf("No bookings found.\n");
        return;
    }
    
    printf("%-5s %-8s %-12s %-8s %-10s %-8s\n", "ID", "Driver", "Passenger", "Type", "Distance", "Fare");
    
    Booking b;
    int count = 0;
    
    while (fscanf(f, "%d %d %d %d %f %f", &b.booking_id, &b.d_id, &b.p_id, &b.vehicle_type, &b.distance, &b.fare) == 6) 
    {
        const char* type = (b.vehicle_type == 0) ? "Cab" : "Bike";
        printf("%-5d %-8d %-12d %-8s %-10.2f %-8.2f\n", b.booking_id, b.d_id, b.p_id, type, b.distance, b.fare);
        count++;
    }
    
    fclose(f);
    printf("Total bookings: %d\n", count);
}

// 13. Range Search for Passenger IDs
void rangeSearch(int p1, int p2) 
{
    if(p1 > p2) 
    {
        printf("Invalid range (p1 should be <= p2)\n");
        return;
    }
    
    if(passengerRoot == NULL) 
    {
        printf("No passengers found in the system.\n");
        return;
    }
    
    BPTreeNode* leaf = getLeftmostLeaf(passengerRoot);
    
    if(leaf == NULL)
    {
        printf("No passenger data found.\n");
        return;
    }
    int found = 0;

    printf("\nPassengers in range [%d, %d]\n", p1, p2);
    printf("%-5s %-20s %-15s %-8s\n", "ID", "Name", "Mobile", "Rides");
    
    while(leaf != NULL)
    {
        for(int i = 0; i < leaf->numKeys; i++)
        {
            Passenger* p = (Passenger*)leaf->ptrs[i];
            if(p->p_id >= p1 && p->p_id <= p2) 
            {
                printf("%-5d %-20s %-15s %-8d\n", p->p_id, p->name, p->mobile, p->frequency);
                found = 1;
            }
        }
        leaf = leaf->next;
    }
    
    if(!found)
    {
        printf("No passengers found in the range [%d, %d]\n", p1, p2);
    }
}

// Main Function

int main()
{
    loadDrivers();
    loadPassengers();
    loadBookings();

    int ch, running = 1;

    while(running == 1)
    {
        printf("MENU\n");
        printf("1 Add Driver\n");
        printf("2 Add Passenger\n");
        printf("3 Request Ride\n");
        printf("4 Complete Ride\n");
        printf("5 Display Top Drivers\n");
        printf("6 Display Frequent Pairs\n");
        printf("7 Display Available Vehicles\n");
        printf("8 Update Driver Location\n");
        printf("9 Delete Driver\n");
        printf("10 Display Booking History\n");
        printf("11 Range Search (Passenger IDs)\n");
        printf("0 Exit\n");

        printf("Enter choice:\n");

        if (scanf("%d", &ch) != 1)
        {
            printf("Invalid input\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if(ch==1)
        {
            int id,x,y,t; char name[50];
            printf("Enter id name type(0 cab,1 bike) x y:\n");
            scanf("%d %s %d %d %d",&id,name,&t,&x,&y);
            clearInputBuffer();
            addDriver(id,name,t,x,y);
        }

        else if(ch==2)
        {
            int id; char n[50],m[20];
            printf("Enter id name mobile:\n");
            scanf("%d %s %s",&id,n,m);
            clearInputBuffer();
            addPassenger(id,n,m);
        }

        else if(ch==3)
        {
            int id,x,y,t;
            printf("Enter p_id x y prefType(0/1/-1):\n");
            scanf("%d %d %d %d",&id,&x,&y,&t);
            clearInputBuffer();
            int bid=requestRide(id,x,y,t);
            if(bid==-1) printf("Ride failed\n");
            else printf("Booking ID: %d\n",bid);
        }

        else if(ch==4)
        {
            int id; float d;
            printf("Enter booking_id distance:\n");
            scanf("%d %f",&id,&d);
            clearInputBuffer();
            completeRide(id,d);
        }

        else if(ch==5)
        {
            displayTopDrivers();
        }

        else if(ch==6)
        {
            displayFrequentPairs();
        }

        else if(ch==7)
        {
            displayAvailableVehicles();
        }

        else if(ch==8)
        {
            int id,x,y;
            printf("Enter id new_x new_y:\n");
            scanf("%d %d %d",&id,&x,&y);
            clearInputBuffer();
            updateDriverLocation(id,x,y);
        }

        else if(ch==9)
        {
            int id;
            printf("Enter driver id:\n");
            scanf("%d",&id);
            clearInputBuffer();
            deleteDriver(id);
        }

        else if(ch==10)
        {
            displayBookingHistory();
        }

        else if(ch==11)
        {
            int p1,p2;
            printf("Enter range p1 p2:\n");
            scanf("%d %d",&p1,&p2);
            clearInputBuffer();
            rangeSearch(p1,p2);
        }

        else if(ch==0)
        {
            saveDrivers();
            savePassengers();
            saveBookings();
            printf("Data saved. Exiting...\n");
            running = 0;
        }
    }
}