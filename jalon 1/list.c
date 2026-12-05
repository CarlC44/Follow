/* ---------------------------------------------------------
   Test unitaire du module liste
	fonctions utilitaires
   ---------------------------------------------------------
   20/10/21	SR	creation
   ---------------------------------------------------------
*/


/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan


Date de Modification : 22/11/2026

Dernière Modification : 04/11/2026

*/
/*----------------------------------------------------------*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/* taille maximum de la chaine representant les valeurs dans la liste */
#define LIST_AS_A_STRING_MAX_SIZE 1024
/* taille maximum de la chaine representant la valeur d'un noeud de la liste */
#define NODE_AS_A_STRING_MAX_SIZE 100

/* -----------------------------------------------------------------
   Conversion d'un noeud pointant sur une donnée de type int
	en chaine de caracteres
   -----------------------------------------------------------------
   node		: pointeur sur le noeud à convertir
   buffer (PS) 	: tampon contenant la chaine obtenue
   size		: taille maximum de la chaine
   -----------------------------------------------------------------
   retourne 1 si la chaine converti est trop longue pour le tampon
	    0 sinon
   -----------------------------------------------------------------
*/
s_node * list_create(void) {

	return NULL;
}

void * list_get_data ( const s_node* node ) {
	return node->element;
}

void list_set_data ( s_node * node , void * data ) {
  
	node->element=data;

}

s_node *list_next ( s_node * node ) {
 
	return node->next;
}


s_node * list_insert (s_node* head , void* data ) {
    
	s_node *noeud=(s_node*)malloc(sizeof(s_node));

	if (noeud == NULL) {
		exit(1);

	}

	noeud->element=data;

	noeud->next=head;

	return noeud;

}

s_node * list_append ( s_node * head , void * data ) {
	s_node * noeud=(s_node*)malloc(sizeof(s_node));
	if (noeud == NULL) {
		exit(1);
		
	}
    
	noeud->element=data;

	if(head->next==NULL) {
		head->next=noeud;

	}else{
		s_node * current =head;

		while(current->next != NULL) {

		current=current->next;

	 	}

		current->next= noeud;

 }
	return head;
}



void affiche(s_node * head) {  // pour afficher un noeud pour les entiers

    s_node * current=head;


	while(current!=NULL) {
	
		int* p=(int*) list_get_data(current);
		printf(" %d -> ",*p);    
		current=current->next;

	}
  
	printf("NULL \n");
	
}




s_node * list_remove ( s_node * head , void * data ) {  // TODO : savoir si la fonction va supprimer la tête 
	
	s_node * tmp = head;

	int n=1;
    
	if(head == NULL) {
		return head;
	}
	if (list_get_data(head) == data) {
		head=list_headRemove(head);
		return head;
	
	}

	while(tmp->next!=NULL) {
		
       if(list_get_data(tmp->next)==data && n!=0 ){ // si on arrive à la première occurrence  de l'élément
            s_node * rm=tmp->next;

			tmp->next=rm->next; // on point sur l'objet qui suit si A->B->C alors on a B->C
			free(rm);
			n=0;
			return head;
	   }

	   tmp=tmp->next;
	}
     
	



	return head;
}

s_node * list_headRemove (s_node *head) {

	if (head == NULL) return head;
	s_node * tmp =head;

	head=head->next;

	free(tmp);

	return head;
}


void list_destroy( s_node * head ) {
    
	
	while(head!= NULL){
		s_node * rm = head;
        head=head->next;
		free(rm);
	}
}


int compare(s_node *node,void *data) { // fonction avec des entiers ??
	int * head = (int *) node->element;
	int * d = (int *) data;

	if (*head < *d) { return -1; }

	else if (*head >*d) {return 1;}

	else {return 0;}
	
}



s_node * list_orderedAppend(s_node ** head,int(*compare)(s_node *,void *),void *param) {

	s_node * noeud=(s_node*)malloc(sizeof(s_node));

	if (noeud == NULL) {
		exit(1);

	}

	noeud->element=param;

	if (*head==NULL) {
		noeud->next=NULL;
		*head=noeud;
		return noeud;
	}
	if(compare(*head,param)==0) {
		free(noeud);
		return NULL;
	}
	if (compare(*head,param) == 1) { // si head est supérieur à param
	   noeud->next=*head;
	   *head=noeud;
		return noeud;
	} 
	
	else {
		s_node * tmp = *head;
		while (tmp->next !=NULL && compare(tmp->next,param) == -1 ){ // si l'élément courant est inferieur à la data
			
			tmp=tmp->next;
		}
		
		if (tmp->next !=NULL && compare(tmp->next,param) == 0) { // si le noeud est déjà dans la liste il ne rentre pas
			free(noeud);
			return NULL;
		}

		noeud->next=tmp->next;
		tmp->next=noeud;
		

		return noeud;
	}

	

}




int node_int_to_string(s_node * node, char *buffer, int size) {
	int * value;
	int str_length;

	value=(int *)list_get_data(node);
	str_length=snprintf(buffer, size, "%d", *value);
	return (str_length >= size);  // voir man snprintf (return value)
}


/* -----------------------------------------------------------------
   Conversion des données d'une liste en chaine de caracteres
	Les donnéees sont separees par ->
   -----------------------------------------------------------------
   head		 : pointeur sur la tete de liste
   node_to_string: fonction pour convertir la valeur d'un noeud
   -----------------------------------------------------------------
   retourne  la chaine de caractères representant la liste
   -----------------------------------------------------------------
*/
char *  list_to_string (s_node * head,  
		       int (*node_to_string)(s_node * node, char * buffer, int buffer_size))  {

	static char list_as_a_string[LIST_AS_A_STRING_MAX_SIZE];
	static char buffer[NODE_AS_A_STRING_MAX_SIZE];
	int length = 0;

	int max_length = LIST_AS_A_STRING_MAX_SIZE - 5;	
		// 5 : reserve pour la fin de chaine (null ou ...)

	while( head && length<max_length-1 ) {
		int append;
	 	(void)(*node_to_string)(head, buffer, NODE_AS_A_STRING_MAX_SIZE-1);	

		append = snprintf( list_as_a_string+length , 
			            max_length - length, "%s", buffer); 
		if ( append >= max_length-length ) length = max_length-1;
		else			           length += append;	

		append = snprintf( list_as_a_string+length , 
			            max_length - length, " -> "); s_node* listordereAppend ( s_node ** head ,int ( *compare ) ( s_node * , void * ) ,void * param );
		if ( append >= max_length-length ) length = max_length-1;
		else			           length += append;	

		head=list_next(head);
	}
	if (length==max_length-1)
		sprintf( list_as_a_string+length , " ...");  
			// incomplet, tampon trop petit
	else
		sprintf( list_as_a_string+length , "null"); 
		
	return list_as_a_string;
}

/* -----------------------------------------------------------------
   Compare la chaine representant une liste a une chaine attendu 
   -----------------------------------------------------------------
   head		 : pointeur sur la tete de liste
   node_to_string: fonction pour convertir la valeur d'un noeud
   waited	 : chaine de caractère attendue
   -----------------------------------------------------------------
   retourne 1 si le résultat recu est celui attendu
            0 sinon
   -----------------------------------------------------------------
*/
int check_list_state(s_node * head,  int (*node_to_string)(s_node * node, char * buffer, int size),
		 const char * waited) {
	char * obtained=list_to_string(head, node_to_string);
	if ( strcmp(waited, obtained) != 0 ) {
		fprintf(stderr, "Attendu : %s \n Obtenu : %s\n", waited, obtained);
		return 0;
	}
	return 1;
}



