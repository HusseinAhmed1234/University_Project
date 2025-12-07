#include <stdio.h>
#include <raylib.h>
#include <stdlib.h>

//-------------------------------------------------------------------------------------------------
// Screen settings
#define Screen_width 800
#define Screen_height 600
#define Screen_title "SNAKE GAME"
#define Cell_size 20
#define Grid_width (Screen_width / Cell_size)
#define Grid_height (Screen_height / Cell_size)
int score = 0;
int highest_score = 0;
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Game objects
typedef struct Block{
    int x;
    int y;
    int x_dir;
    int y_dir;
    struct Block *next;
} Block;
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Snake functions
Block snake_segment() {
    Block *segment = malloc(sizeof(Block));
    segment->x = Grid_width / 2;
    segment->y = Grid_height / 2;
    segment->x_dir = 0;
    segment->y_dir = 0;
    segment->next = NULL;
    return *segment;
}

void draw_snake_segment(Block *segment) {
    DrawRectangle(segment->x * Cell_size, segment->y * Cell_size, Cell_size, Cell_size, GREEN);
}

void move_snake_segment(Block *head) {

    switch(GetKeyPressed()) {
        case KEY_UP:
        case KEY_W:
            if( head->y_dir != 1 ) {// Prevent reversing direction
            head->x_dir = 0;
            head->y_dir = -1;
            }
            break;
        case KEY_DOWN:
        case KEY_S:
            if( head->y_dir != -1 ) {// Prevent reversing direction
            head->x_dir = 0;
            head->y_dir = 1;
            }
            break;
        case KEY_LEFT:
        case KEY_A:
            if( head->x_dir != 1 ) {// Prevent reversing direction
            head->x_dir = -1;
            head->y_dir = 0;
            }
            break;
        case KEY_RIGHT:
        case KEY_D:
            if( head->x_dir != -1 ) {// Prevent reversing direction
            head->x_dir = 1;
            head->y_dir = 0;
            }
            break;
        default:
            break;
    }

    // Wrap around screen edges
    if (head->x < 0) head->x = Grid_width - 1;
    if (head->x >= Grid_width) head->x = 0;
    if (head->y < 0) head->y = Grid_height - 1;
    if (head->y >= Grid_height) head->y = 0;

    // Move head
    int prev_x = head->x;
    int prev_y = head->y;

    head->x += head->x_dir;
    head->y += head->y_dir;

    // Move current segment
    for (Block *current = head->next; current != NULL; current = current->next) {
        int temp_x = current->x;
        int temp_y = current->y;
        
        current->x = prev_x;
        current->y = prev_y;

        prev_x = temp_x;
        prev_y = temp_y;
    }

}

void grow_snake_segment(Block *head) {
    Block *new_segment = malloc(sizeof(Block));
    for(Block *current = head; current != NULL; current = current->next) {
        if (current->next == NULL) {
            new_segment->x = current->x - current->x_dir;
            new_segment->y = current->y - current->y_dir;
            new_segment->x_dir = current->x_dir;
            new_segment->y_dir = current->y_dir;
            new_segment->next = NULL;
            current->next = new_segment;
            return;
        }
    }
}

void draw_snake(Block *head) {
    for(Block *current = head; current != NULL; current = current->next) {
        draw_snake_segment(current);
    }
}

int snake_collision( Block *head ) {
    for( Block *current = head->next; current != NULL; current = current->next ) {
        if( head->x == current->x && head->y == current->y ) {
            return 1;
        }
    }
    return 0;
}

//-------------------------------------------------------------------------------------------------
// Food functions

Block make_food() {
    Block *food = malloc( sizeof( Block ) );
    food->x = GetRandomValue( 0, Grid_width - 1 );
    food->y = GetRandomValue( 0, Grid_height - 1 );
    food->x_dir = 0;
    food->y_dir = 0;
    food->next = NULL;
    return *food;
}

void draw_food( Block *food ) {
    DrawRectangle( food->x * Cell_size, food->y * Cell_size, Cell_size, Cell_size, RED );
}

void food_respawn( Block *food ) {
    food->x = GetRandomValue( 0, Grid_width - 1 );
    food->y = GetRandomValue( 0, Grid_height - 1 );
}

void food_colliction( Block *snake_head, Block *food ) {
        for( Block *current = snake_head; current != NULL; current = current->next ) {
            if( current->x == food->x && current->y == food->y ) {
                food_respawn( food );
                food_colliction( snake_head, food );    
            }
        }
}
//-------------------------------------------------------------------------------------------------
// Game loop
int game_loop() {
    
//-------------------------------------------------------------------------------------------------
// Game objects initialization
    Block food = make_food();
    Block snake_head = snake_segment();
//-------------------------------------------------------------------------------------------------

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        
        //----------------------------------------------------------
        // Input handling
        DrawText( TextFormat( "Score: %d", score ), 10, 10, 20, LIGHTGRAY );
        DrawText( TextFormat( "Highest Score: %d", highest_score ), 10, 40, 20, LIGHTGRAY );

        draw_food(&food);
        // Food collision detection
        if (snake_head.x == food.x && snake_head.y == food.y) {
            food_colliction(&snake_head, &food);
            score++;
            if (score % 5 == 0 && score != 0 && GetFPS() < 21) {
                // Increase speed every 5 points
                SetTargetFPS(GetFPS() + 2);
            }
            grow_snake_segment(&snake_head);
        }

        draw_snake(&snake_head);
        move_snake_segment(&snake_head);
        
        // Collision detection with self
        if ( snake_collision( &snake_head ) ) {
            //---------------------------------- Game Over Screen ----------------------------------
            int final_score = score;
            if (final_score > highest_score) {
                highest_score = final_score;
            }
            while (1) {
                BeginDrawing();
                ClearBackground(BLACK);
                DrawRectangleRec((Rectangle){Screen_width / 4, Screen_height / 3, Screen_width / 2, Screen_height / 3}, DARKGRAY);
                DrawText("GAME OVER!", Screen_width / 2 - MeasureText("GAME OVER!", 40) / 2, Screen_height / 3 + 20, 40, RED);
                DrawText(TextFormat("Score: %d", final_score), Screen_width / 2 - MeasureText(TextFormat("Score: %d", final_score), 20) / 2, Screen_height / 3 + 60, 20, LIGHTGRAY);
                DrawText(TextFormat("Highest Score: %d", highest_score), Screen_width / 2 - MeasureText(TextFormat("Highest Score: %d", highest_score), 20) / 2, Screen_height / 3 + 90, 20, LIGHTGRAY);
                DrawText("Press R to Restart or ESC to Quit", Screen_width / 2 - MeasureText("Press R to Restart or ESC to Quit", 20) / 2, Screen_height / 3 + 130, 20, LIGHTGRAY);
                EndDrawing();
                switch (GetKeyPressed()) {
                    case KEY_R:
                        score = 0;
                        snake_head = snake_segment();
                        food = make_food();
                        game_loop();
                    case KEY_ESCAPE:
                        CloseWindow();
                        return 0;
                }
            }
            //--------------------------------------------------------------------------------------
        }
    EndDrawing();
    }
    CloseWindow();
    return 0;
}

//-------------------------------------------------------------------------------------------------
// main function
int main() {
    InitWindow( Screen_width, Screen_height, Screen_title );
    SetTargetFPS( 7 );
    return game_loop();
}
//-------------------------------------------------------------------------------------------------