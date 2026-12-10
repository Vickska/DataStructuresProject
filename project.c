#pragma warning (disable: 4996)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// defining the constant bucket size
#define SIZE 127

//Defining structure for parcel information
typedef struct Parcel
{
	char* destination;
	float weight;
	float value;
	struct Parcel* LeftChild;
	struct Parcel* RightChild;

}Parcel;

//Defining structure for hash table
typedef struct hashTable {
	Parcel* Table[SIZE];
}hashTable;

// Function prototypes
Parcel* InitializeParcel(char* destination, float weight, float value);
Parcel* InsertParcelInTree(Parcel* parent, char* destination, float weight, float value);
hashTable* initializeHashTable();
unsigned long hash(char* destination);
void LoadParcels(char* filename, struct hashTable* hashTable);

int main(void) {

	hashTable* parcelHashTable = initializeHashTable();
	LoadParcels("Couriers.txt", parcelHashTable);
	
	return 0;
}

// FUNCTION : initializeParcel()
// DESCRIPTION: 
//      This function initializes a new node to store parcel information
// PARAMETERS:
//	   char* destination: the destination of parcel being added to a node
//     float weight: the weight of the parcel being added to a node
//     float value: the value of the parcel being added to a node
// RETURNS:
//		Parcel* node: the new node containing the parcel information
Parcel* InitializeParcel(char* destination, float weight, float value) {

	//allocating memory for the nameNode
	Parcel* node = (Parcel*)malloc(sizeof(Parcel));

	// if there is no memory, null is returned
	if (node == NULL) {
		printf("Memory allocation failed.\n");
		return NULL;
	}

	//allocating memory for the destination string
	node->destination = malloc(strlen(destination) + 1);

	// if there is no memory, the node memory is freed and null is returned
	if (node->destination == NULL) {
		free(node);
		return NULL;
	}

	// updating the node info
	strcpy(node->destination, destination);
	node->weight = weight;
	node->value = value;
	node->LeftChild = NULL;
	node->RightChild = NULL;

	return node;
}

// FUNCTION : initializeHashTable()
// DESCRIPTION: 
//      This function initializes the hash table and all its buckets
// PARAMETERS:
//		None.
// RETURNS:
//		hashTable* nameHashTable: the initialized hash table
hashTable* initializeHashTable() {

	//allocating memory for the hash table
	hashTable* nameHashTable = (hashTable*)malloc(sizeof(hashTable));

	// if memory allocation fails, an error is shown
	if (nameHashTable == NULL) {
		printf("Memory allocation failed.\n");
		exit(1);
	}

	// going through each bucket in the hash table and setting its head to NULL
	for (int i = 0; i < SIZE; i++) {
		nameHashTable->Table[i] = NULL;
	}

	// returning the hash table
	return nameHashTable;
}

// FUNCTION : InsertParcelInTree()
// DESCRIPTION: 
//      This function inserts a new parcel into a tree structure in its correct position based on weight
// PARAMETERS:
//	   Parcel* parent: the parent node of the tree where the new parcel is being added
//	   char* destination: the destination of the parcel being added
//     float weight: the weight of the parcel being added
//     float value: the value of the parcel being added
// RETURNS:
//		Parcel* head: the head of the tree being inserted to
Parcel* InsertParcelInTree(Parcel* parent, char* destination, float weight, float value) {
	
	//Adding a new node to the tree if the parent is null
	if (parent == NULL) { 
		return InitializeParcel(destination, weight, value);
	}

	//Check if node should be inserted to the left
	if (weight < parent->weight) {
		parent->LeftChild = InsertParcelInTree(parent->LeftChild, destination, weight, value);
	}
	else if (weight > parent->weight) {
		parent->RightChild = InsertParcelInTree(parent->RightChild, destination, weight, value);
	}

	return parent;
}


// FUNCTION : hash()
// DESCRIPTION: 
//      This function hashes a parcel's destination and gets its bucket number
// PARAMETERS:
//		char* destination: the destination being inserted into the hash table
// RETURNS:
//		unsigned long hash: the bucket number of the destination
unsigned long hash(char* destination) {

	// using the djb2 function for hashing
		unsigned long hash = 5381;
		int c;
		while ((c = *destination++)) {
			hash = ((hash << 5) + hash) + c; 
		}

		// returning the bucket number
		return hash % SIZE;

}



// FUNCTION : LoadParcels()
// DESCRIPTION: 
//      This function reads the parcel information from a file and loads it into the hash table
// PARAMETERS:
//		char* filename: the name of the file containing the parcel information
//		char* hashTable: the hash table where the parcel information will be stored
// RETURNS:
//		none.
void LoadParcels(char* filename, struct hashTable* hashTable) {
	//Opening the name file to read from
	FILE* file = fopen(filename, "r");

	if (file == NULL) {
		printf("Error opening file");
		exit(1);
	}

	//Creating a buffer for the data
	char buffer[100];

	//create an array to hold the parcel's information
	char* destination = malloc(sizeof(destination));
	char weight[10];
	char value[10];


	while (fgets(buffer, sizeof(buffer), file)) {

		// removing the new line character from the end of the read line
		buffer[strcspn(buffer, "\n")] = '\0';

		// Using strtok to separate the parcel information into the destination, weight, and value
		char* info = strtok(buffer, "|");

		while (info != NULL) {
			strcpy(destination, info);
			info = strtok(NULL, "|");
			strcpy(weight, info);
			info = strtok(NULL, "|");
			strcpy(value, info);
			info = strtok(NULL, "|");
		}
		
		// converting the weight and value strings to floats
		float weightFloat = strtof(weight, NULL);
		float valueFloat = strtof(value, NULL);
		
		//creating a new parcel node with the destination, weight, and value
		Parcel *newParcel = InitializeParcel(destination, weightFloat, valueFloat);

		//inserting the new parcel into the tree structure in the correct position based on weight
		unsigned long bucket = hash(destination);
		hashTable->Table[bucket] = InsertParcelInTree(hashTable->Table[bucket], destination, weightFloat, valueFloat);

	}

	//closing the file after reading all the parcel information
	fclose(file);
}

