#pragma warning (disable: 4996)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// defining the constant bucket size
#define SIZE 127

//defining the constant for country size
#define COUNTRY_SIZE 50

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
void printTree(Parcel* root);
void DisplayByCountry(hashTable* hashTable);
void DisplayLoadAndValuation(hashTable* hashTable);
char* GetCountryName(hashTable* hashTable, char* country);
void CalculateTotals(Parcel* root, float* totalweight, float* totalvalue);
void DisplayLightestAndHeaviestParcel(hashTable* hashTable);



int main(void) {

	hashTable* parcelHashTable = initializeHashTable();
	LoadParcels("Couriers.txt", parcelHashTable);
	
	int running = 1;

	while (running) {
		printf("Parcel Info Menu\n");
		printf("1. Enter country name and display all the parcels details\n");
		printf("2. Enter country and weight pair and display parcel details\n");
		printf("3. Display the total parcel load and valuation for a country\n");
		printf("4. Enter the country name and display cheapest and most expensive parcel's details.\n");
		printf("5. Enter the country name and display lightest and heaviest parcel for the country.\n");
		printf("6. Exit the application\n");

	}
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
//		hashTable* hashTable: the hash table where the parcel information will be stored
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
	char* destination = malloc(COUNTRY_SIZE);
	char weight[10];
	char value[10];


	while (fgets(buffer, sizeof(buffer), file)) {

		// removing the new line character from the end of the read line
		buffer[strcspn(buffer, "\n")] = '\0';

		// Using strtok to separate the parcel information into the destination, weight, and value
		char* info = strtok(buffer, "|");

		while (info != NULL) {
			// removing any whitespace from the beginning of the destination string
			while (*info == ' ')
			{
				info++;
			}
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
		
		//inserting the new parcel into the tree structure in the correct position based on weight
		unsigned long bucket = hash(destination);
		hashTable->Table[bucket] = InsertParcelInTree(hashTable->Table[bucket], destination, weightFloat, valueFloat);

	}

	//closing the file after reading all the parcel information
	fclose(file);

	free(destination);
}

// FUNCTION : printTree()
// DESCRIPTION: 
//      This function prints the contents of a parcel tree
// PARAMETERS:
//		Parcel* root: the root of the tree to print
// RETURNS:
//		none.
void printTree(Parcel* root)
{
	// If the tree is empty, exit the function
	if (root == NULL)
		return;

	// Traverse left subtree
	printTree(root->LeftChild);

	// Print the current node's data
	printf("%-15s %-10.2f %-10.2f\n", root->destination, root->weight, root->value);

	// Traverse right subtree
	printTree(root->RightChild);


}

// FUNCTION : GetCountryName()
// DESCRIPTION: 
//      This function takes user input for a country name and determines whether it exists in the hash table.
// PARAMETERS:
//		hashTable* hashTable: the hash table where the parcel information is stored
//		char* country: the country name entered by the user
// RETURNS:
//		char *: the country name if it exists in the hash table, NULL otherwise
char* GetCountryName(hashTable* hashTable, char* country) {

	//Getting the country name from the user
	printf("Enter the country name: ");
	fgets(country, COUNTRY_SIZE, stdin);
	country[strcspn(country, "\n")] = '\0';

	// Finding the bucket for the country and using the root of the tree in that bucket to get data for all parcels for that country
	unsigned long bucket = hash(country);
	Parcel* root = hashTable->Table[bucket];
	if (root == NULL) {
		printf("No parcels found for country: %s\n", country);
		printf("Please enter the country name as it appears in the file. i.e [Italy] [Trinidad & Tobago] [Russian Federation]\n\n");
		return NULL;
	}
	//checking if the hashtable bucket and country match 
	else if (strcmp(root->destination, country) != 0)
	{
		printf("No parcels found for country: %s\n", country);
		printf("Please enter the country name as it appears in the file. i.e [Italy] [Trinidad & Tobago] [Russian Federation]\n\n");
		return NULL;
	}

	return country;
}


// FUNCTION : DisplayByCountry()
// DESCRIPTION: 
//      This function takes user input for a country name and displays all parcels for that country in order
// PARAMETERS:
//		hashTable* hashTable: the hash table where the parcel information is stored
// RETURNS:
//		none.
void DisplayByCountry(hashTable* hashTable) {

	//Getting the country name from the user
	char country[50];
	if (GetCountryName(hashTable, country) == NULL) {
		return;
	}

	// Finding the bucket for the country and using the root of the tree in that bucket to print all parcels for that country
	unsigned long bucket = hash(country);
	Parcel* root = hashTable->Table[bucket];

	printf("\n");
	printf("Parcels for country: %s\n\n", country);
	printf("%-15s %-10s %-10s\n", "Destination", "Weight (g)", "Value ($)");
	printTree(root);
	printf("\n");

	
};


// FUNCTION : CalculateTotals()
// DESCRIPTION: 
//      This function calculates the total weight and value of parcels for a given country.
// PARAMETERS:
//		Parcel* root: the root of the binary search tree for the country
//		float* totalweight: a pointer to the variable storing the total weight
//		float* totalvalue: a pointer to the variable storing the total value
// RETURNS:
//		None.
void CalculateTotals(Parcel* root, float* totalweight, float* totalvalue) {
	if (root == NULL) {
		return;
	}
	// Traverse left subtree
	CalculateTotals(root->LeftChild, totalweight, totalvalue);

	// Add the current node's data to the totals
	*totalweight += root->weight;
	*totalvalue += root->value;

	// Traverse right subtree
	CalculateTotals(root->RightChild, totalweight, totalvalue);
}

// FUNCTION : DisplayLoadAndValuation()
// DESCRIPTION: 
//      This function takes user input for a country name and determines prints its total parcel load and valuation if it exists in the hash table.
// PARAMETERS:
//		hashTable* hashTable: the hash table where the parcel information is stored
// RETURNS:
//		None.
void DisplayLoadAndValuation(hashTable* hashTable) {
	
	//Getting the country name from the user
	char country[50];
	if (GetCountryName(hashTable, country) == NULL) {
		return;
	}

	//Creating variables to store total parcel load and valuation for the country
	float totalweight = 0;
	float totalvalue = 0.0;

	// Finding the bucket for the country and using the root of the tree in that bucket to get data for all parcels for that country
	unsigned long bucket = hash(country);
	Parcel* root = hashTable->Table[bucket];
	
	CalculateTotals(root, &totalweight, &totalvalue);
	printf("\n");
	printf("%s\n", country);
	printf("_______________\n");
	printf("Cumulative parcel load: %.0f g\n", totalweight);
	printf("Total valuation: $%.2f\n\n", totalvalue);

}


// FUNCTION : DisplayLightestAndHeaviestParcel()
// DESCRIPTION: 
//      This function takes user input for a country name and determines prints its lightes and heaviest parcel if it exists in the hash table.
// PARAMETERS:
//		hashTable* hashTable: the hash table where the parcel information is stored
// RETURNS:
//		None.
void DisplayLightestAndHeaviestParcel(hashTable* hashTable) {

	//Getting the country name from the user
	char country[50];
	if (GetCountryName(hashTable, country) == NULL) {
		return;
	}
	// Finding the bucket for the country and using the root of the tree in that bucket to get data for all parcels for that country
	unsigned long bucket = hash(country);
	Parcel* root = hashTable->Table[bucket];

	// Finding the lightest and heaviest parcels

	//Traversing the left child of the tree to find the lightest parcel
	Parcel* lightestParcel= root;
	while (lightestParcel->LeftChild != NULL) {
		lightestParcel = lightestParcel->LeftChild;
	}

	//Traversing the right child of the tree to find the heaviest parcel
	Parcel* heaviestParcel = root;
	while (heaviestParcel->RightChild != NULL) {
		heaviestParcel = heaviestParcel->RightChild;
	}
	printf("\n");
	printf("%s\n", country);
	printf("_______________\n");
	printf("Lightest parcel:\n");
	printf("%-10s %-10s\n", "Weight (g)", "Value ($)");
	printf("%-10.2f %-10.2f\n\n", lightestParcel->weight, lightestParcel->value);
	printf("Heaviest parcel:\n");
	printf("%-10s %-10s\n", "Weight (g)", "Value ($)");
	printf("%-10.2f %-10.2f\n\n", heaviestParcel->weight, heaviestParcel->value);
}
