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

int main(void) {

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