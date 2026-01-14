//## --------------------LRU CACHE DSA PROJECT-------------------- ##//
/*	=======================                     ======================== 
*/

#include <stdio.h>
#include <stdlib.h>




//------------section for  hashmap implementation ------------------

  // currenty the elements stored in the cache are numeric we dobt beed a hashnap








//------------section for  linked list implementation ------------------

struct Node{
  int data;
  struct Node *prev;
  struct Node *next;
};

struct Node *head =NULL;   //we will add to head 
struct Node *tail=NULL;   //remove from tail

int currentSize=0; 
int maxSize=10;   //capacity of our lRU cache 

struct Node * createNode(int data){
  struct Node * newNode = (struct Node *)malloc(sizeof(struct Node));
  if(newNode==NULL){
	  printf("memory allocation error \n");
	  exit(1);
  }
  newNode->data=data;
  newNode->prev=NULL;
  newNode->next=NULL;
  return newNode;
}

void removeLeastUsedNode(){
  if(currentSize==0){
	 printf("canot remove from empty linkeList \n");
	 exit(1);
  }else if(currentSize==1){
	 free(tail);
	 tail=NULL;
	 head=NULL;
	 currentSize=0;
  }else{
	 struct Node *newTail= tail->prev;
	 newTail->next=NULL;
	 free(tail);
	 tail=newTail;
	 currentSize--;
  }
}

void addNode(int data){
  if(head==NULL){
		struct Node *newNode=createNode(data);
		head=newNode;
		tail=newNode;
		currentSize=1;
  }else if(currentSize<maxSize){ //case where LRU cache has capacity left , so just add without removing 
		struct Node *newNode = createNode(data);
	   newNode->next=head;
		head->prev=newNode;
		head=newNode;
		currentSize++;
  }else{  //current size is greater than or equal to capacity remove last node then add newNode 
	 removeLeastUsedNode();
	 addNode(data); 
  }
} 

void getNode(int key){
  struct Node *iter=head;
  while(iter!=NULL){     //we have to update this to hashmaps later on instead of searching 
	 if(iter->data==key){
		  if(iter==head) return;
        //move the node to the start head
		  struct Node *prevIter=iter->prev;
		  prevIter->next=iter->next;
		  iter->next=head;
		  iter->prev=NULL;
		  head->prev=iter;
		  head=iter;
	 }
	 iter=iter->next;
  }
}


//display function goes here 
void displayCache(){
  struct Node * ptr=head;
  printf("[");
  while(ptr!=NULL){
	 printf("%d,",ptr->data);
	 ptr=ptr->next;
  }
  printf("]\n");
}


int main(){

	 //-----------main menu ------------
	 
    int opt =0;
	 int val=0;
	 while(1){
    printf("----------------WELCOME TO LRU CACHE --------------\n");
	 printf("1)  add a new item to cache \n");
	 printf("2)  use an item from cache \n");
	 printf("3)  displayCache  \n");
	 printf("4)  exit \n");
	 printf("enter your choice : ");
	 scanf("%d",&opt);
	 switch(opt){
		  case 1:
			 printf("enter the value of the item :");
			 scanf("%d",&val);
		    addNode(val);
			 displayCache();
			 break;
		  case 2:
			 printf("enter the value of the item to use :");
			 scanf("%d",&val);
			 getNode(val);
			 displayCache();
			 break;
		  case 3:
			 displayCache();
			 break;
		  case 4:
			 printf("thanks for visiting ....\n");
			 exit(0);
			 break;
	 }
  }
   return 0;
}
