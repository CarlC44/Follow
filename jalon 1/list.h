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


//struct _list_node;
//typedef struct _list_node s_node;

typedef struct s_node {
       void * element;
      struct s_node * next;

}s_node;

//struct list_node {
  //  struct s_node* head;
//};


void affiche(s_node* head) ;
void *list_get_data ( const s_node* node );

void list_set_data ( s_node * node , void * data ) ;

s_node *list_next ( s_node * node ) ;

s_node *list_insert (s_node* head , void* data );

s_node * list_append ( s_node * head , void * data ) ;



s_node * list_create(void) ;
s_node* list_remove ( s_node * head , void * data ) ;

s_node * list_headRemove (s_node *head);

void list_destroy(s_node * head);
s_node * list_orderedAppend(s_node ** head,int(*compare)(s_node *,void *),void*param);

int compare(s_node *node,void *data);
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



int node_int_to_string(s_node * node, 
		       char *buffer, 
		       int size);

/* -----------------------------------------------------------------
   Conversion des données d'une liste en chaine de caracteres
	Les donnéees sont separees par ->
   -----------------------------------------------------------------
   head		 : pointeur sur la tete de liste
   node_to_string: fonction pour convertir la valeur d'un noeud
   --------------------void affiche(s_node* head) ---------------------------------------------
   retourne  la chaine de caractères representant la liste
   -----------------------------------------------------------------
*/
char *  list_to_string (s_node * head,  
		        int (*node_to_string)(s_node * node, char * buffer, 
			int buffer_size));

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
int check_list_state (s_node * head,  
		      int (*node_to_string)(s_node * node, char * buffer, int size),
		      const char * waited);


