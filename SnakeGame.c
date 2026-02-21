#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define RED "\x1b[31m"                  // Red text
#define YELLOW "\x1b[33m"               // Yellow text
#define GREEN   "\x1b[32m"              // Green text
#define BLUE    "\x1b[34m"              // BLUE text
#define MAGENTA "\x1b[35m"              // MAGENTA text
#define CYAN    "\x1b[36m"              // CYAN text
#define RESET "\x1b[0m"                 // Resets text color to original

#define ROW 20
#define COLUMN 20


struct Snakebody{
    char cell;
    int row;
    int column;
    struct Snakebody* next;
};typedef struct Snakebody snakebody;

struct Position{
    int row;
    int column;
};typedef struct Position position;


void create_board(char t[ROW][COLUMN]){
    for(int i=0;i<ROW;i++)
        for(int j=0;j<COLUMN;j++)
            t[i][j]=' ';
}


void display_board(snakebody* head,int food_row,int food_column){        
    system("cls"); // Clear screen each frame (Windows specific)

    char display[ROW][COLUMN];
    create_board(display);
    snakebody* p=head;

    display[food_row][food_column]='F';
    while(p){
        display[p->row][p->column]=p->cell;
        p=p->next;
    }

    printf(YELLOW);
    for (int m=0;m<COLUMN*2;m++)
        printf("_");
    
    for(int i=0;i<ROW;i++){
        printf("\n#");

        for(int j=0;j<COLUMN;j++){

            if (display[i][j]=='-' || display[i][j]=='O'){        // (Snake)         <--- might add '|' for going up
                printf(GREEN);
                printf(" %c",display[i][j]);
                printf(YELLOW);
            }
            else if (display[i][j]=='F'){                         // (Food)
                printf(RED);
                printf(" F");
                printf(YELLOW);
            }
            else if(j<COLUMN-1)                                                 // (Empty Cells)
                printf(" %c",display[i][j]);    //check this condition
        }
        printf("#");
    }

    printf("\n");
    for (int m=0;m<COLUMN*2;m++)
        printf("#");
    
    printf(RESET);
}

char user_input(char old_input){
    
    char key=getch();
    if (
        (key==old_input)
    ||  ((key!='z') &&  (key!='s') &&  (key!='q') &&  (key!='d'))   // checks if the key is invalid
    ||  (key=='z' && old_input=='s') // prevents illegal (cheaty) moves (like going back where you came from)
    ||  (key=='s' && old_input=='z') 
    ||  (key=='q' && old_input=='d') 
    ||  (key=='d' && old_input=='q')
        )
        return old_input;
    
    return key;
}


snakebody* add_node(snakebody* head){
    
    snakebody* new_node=(snakebody*) malloc (sizeof(snakebody));
    new_node->next=NULL;

    if (!head)
        return new_node;
    
    else{    
        snakebody* p=head;
        while(p->next)
            p=p->next;
        p->next=new_node;
    }
    return head;
}

snakebody* delete_node(snakebody* head){    //deletes the tail of the snake (last cell)
    if (head==NULL)
        return NULL;

    if (head->next==NULL){
        free(head);
        head=NULL;
    }
    else{
        snakebody* p=head;
        while(p->next->next)
            p=p->next;
        free(p->next);
        p->next=NULL;
    }
    return head;
}

snakebody* create_head_tail(snakebody* head,int initial_size){  // creates the body of the snake (from head to tail)
    
    for (int i=0;i<initial_size;i++)
        head=add_node(head);
    
    head->cell='O';             // O represents the head of the snake
    snakebody* p=head->next;

    while(p){
        p->cell='-';            // - represents the body/tail of the snake
        p=p->next;
    }

    return head;
}

snakebody* update_snake_body(snakebody* head,int prev_row,int prev_column){ 
    // this function modifies the coordinates of the nodes after head   (moving the snake)
    snakebody* p=head->next;
    int temp_row;
    int temp_column;

    while(p){
        temp_row=p->row;
        temp_column=p->column;

        /*if (p->row=prev_row+1 || p->row==prev_row-1)    // new addition
            p->cell='|';
        else
            p->cell='-';
        */
        p->row=prev_row;
        p->column=prev_column;
        
        prev_row=temp_row;
        prev_column=temp_column;

        p=p->next;
    }
    return head;
}

snakebody* move_snake(snakebody* head,char input){
    int prev_row=head->row;
    int prev_column=head->column;

    switch(input){
        case 'z':                   //  Up
            head->row=head->row-1;
            break;
        case 's':                   //  Down
            head->row=head->row+1;
            break;
        case 'd':                   //  Right
            head->column=head->column+1;
            break;
        case 'q':                   //  Left
            head->column=head->column-1;
            break;
        default:
            break;
    }

    head=update_snake_body(head,prev_row,prev_column);

    return head;
}


snakebody* move_and_grow_snake(snakebody* head ,char input ,int foodexists){   
    // extends the snake if it ate , else it moves normally

    if (foodexists==0){         // food doesn't exist means the head is on the food (currently eating it)
        snakebody* p=head;

        while(p->next)
            p=p->next;
        
        int last_row=p->row;
        int last_column=p->column;

        head=add_node(head);
        head=move_snake(head,input);

        p->next->row=last_row;
        p->next->column=last_column;
        p->cell='-';
        // could place food_spawn_logic() here to spawn food immediatly after the snake ate it
    }
    
    else
        head=move_snake(head,input);

    return head;
}


snakebody* food_spawning_logic(snakebody* head ,int foodexists, int* food_row , int* food_column){
    
    if (foodexists)
        return head;
    
    snakebody* p;
    int exist,i,j;
    int number_of_free_cells=0;
    position freecells[ROW*COLUMN]; // a "lil" memory waste

    for(i=0;i<ROW;i++){
        for(j=0 ;j<COLUMN;j++){
            p=head;
            exist=1;

            while(p){
                if (i==p->row && j==p->column){
                    exist=0;
                    break;
                }
                p=p->next;
            }

            if (exist){
                freecells[number_of_free_cells].row=i;
                freecells[number_of_free_cells++].column=j;
            }
        }
    }
 
    if (number_of_free_cells==0)   // if the snake fills the entire board (might tweak it later if there are less than 2 or 3 free cells)
        return head;

    int random_cell= rand() % (number_of_free_cells) ;
    
    *food_row=freecells[random_cell].row;
    *food_column=freecells[random_cell].column;

    return head;
}

int does_food_exists(snakebody* head,int food_row,int food_column){
    if (head->row == food_row && head->column == food_column)
        return 0;
    else 
        return 1;
}

int collision(snakebody* head){     // return 1 = lost || return 0 = still not lost
    
    // Wall Collision (if the snake's head touches or somehow exceedsd the bound of the board ) 

    if ((head->row<0 || head->row >=ROW) 
      ||(head->column<0 || head->column >=COLUMN))    
        return 1;
    
    // Self Collision (if the snake's head touches itself (body/tail) )

    snakebody* tail=head->next;

    while(tail){
        if (head->row==tail->row && head->column==tail->column)
            return 1;

        tail=tail->next;
    }

    return 0;
}


snakebody* create_snake(snakebody* head){
    //this function is a "bit" static and might crash the program if the #define ROW and COLUMN values change(decrease) 
    head=create_head_tail(head,4);   // 4 represents the length the snake begins with (3 tails '-' and 1 head 'O')
    
    head->row=ROW/2;
    head->column=COLUMN/2;

    snakebody* p=head->next;
    int new_column=head->column;
    
    while(p){
        new_column--;
        p->row=head->row;
        p->column=new_column;

        p=p->next;
    }
    return head;
}

snakebody* destroy_snake(snakebody* head){
    snakebody* free_node;
    while(head){
        free_node=head;
        head=head->next;
        free(free_node);
    }
    return NULL;
}

void GameLogic(){
    snakebody* head=NULL;
    int food_row,food_column;
    int food_exists;

    head=create_snake(head);
    head=food_spawning_logic(head,0,&food_row,&food_column);
    
    char old_user_input='d';    // snake begins moving (right)

    while(1){
        display_board(head,food_row,food_column);
        if(kbhit())
            old_user_input=user_input(old_user_input);

        food_exists=does_food_exists(head,food_row,food_column);

        head=move_and_grow_snake(head,old_user_input,food_exists);

        head=food_spawning_logic(head,food_exists,&food_row,&food_column);

        if (collision(head))
            break;

        Sleep(200);     // <--- could be adjusted like game difficulty (the lower the harder , in ms)
    }

    head=destroy_snake(head);               // freeing allocated nodes with malloc
    printf(RED"\n[You Lost]\n"RESET);       // can't really "win" in this game can you ? (no need for winning condition)
}

int main(){
    srand(time(NULL));
    GameLogic();
    return 0;
}