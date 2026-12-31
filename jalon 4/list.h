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


Date de Modification : 22/10/2026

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
void affiche_int(s_node * head);

void affiche(s_node * head);


