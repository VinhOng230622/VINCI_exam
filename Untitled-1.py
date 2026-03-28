
import curses
import random
import time
from enum import Enum
from typing import List, Tuple

class Direction(Enum):

    UP = (-1, 0)
    DOWN = (1, 0)
    LEFT = (0, -1)
    RIGHT = (0, 1)

class SnakeGame:
    def __init__(self, stdscr):
        self.stdscr = stdscr
        self.height, self.width = stdscr.getmaxyx()
        
        # Game boundaries (leave space for borders and UI)
        self.game_height = self.height - 4
        self.game_width = self.width - 2
        
        # Initialize game state
        self.reset_game()
        
        # Set up curses
        curses.curs_set(0)  # Hide cursor
        stdscr.nodelay(1)   # Non-blocking input
        stdscr.timeout(100) # Game speed (milliseconds)
        
        # Initialize colors if available
        if curses.has_colors():
            curses.start_color()
            curses.init_pair(1, curses.COLOR_GREEN, curses.COLOR_BLACK)  # Snake
            curses.init_pair(2, curses.COLOR_RED, curses.COLOR_BLACK)    # Food
            curses.init_pair(3, curses.COLOR_YELLOW, curses.COLOR_BLACK) # Score
            curses.init_pair(4, curses.COLOR_WHITE, curses.COLOR_BLACK)  # Border
    
    def reset_game(self):
        """Reset the game to initial state"""
        # Snake starts in the middle
        start_y = self.game_height // 2
        start_x = self.game_width // 2
        self.snake = [(start_y, start_x), (start_y, start_x - 1), (start_y, start_x - 2)]
        self.direction = Direction.RIGHT
        self.score = 0
        self.game_over = False
        self.place_food()
    
    def place_food(self):
        """Place food at a random location not occupied by snake"""
        while True:
            self.food = (
                random.randint(1, self.game_height - 2),
                random.randint(1, self.game_width - 2)
            )
            if self.food not in self.snake:
                break
    
    def handle_input(self):
        """Handle keyboard input"""
        key = self.stdscr.getch()
        
        # Quit game
        if key == ord('q') or key == ord('Q'):
            return False
        
        # Restart game
        if key == ord('r') or key == ord('R') and self.game_over:
            self.reset_game()
            return True
        
        # Movement keys
        new_direction = None
        if key == curses.KEY_UP or key == ord('w') or key == ord('W'):
            new_direction = Direction.UP
        elif key == curses.KEY_DOWN or key == ord('s') or key == ord('S'):
            new_direction = Direction.DOWN
        elif key == curses.KEY_LEFT or key == ord('a') or key == ord('A'):
            new_direction = Direction.LEFT
        elif key == curses.KEY_RIGHT or key == ord('d') or key == ord('D'):
            new_direction = Direction.RIGHT
        
        # Prevent snake from moving backwards into itself
        if new_direction:
            opposite_directions = {
                Direction.UP: Direction.DOWN,
                Direction.DOWN: Direction.UP,
                Direction.LEFT: Direction.RIGHT,
                Direction.RIGHT: Direction.LEFT
            }
            if new_direction != opposite_directions[self.direction]:
                self.direction = new_direction
        
        return True
    
    def update_game(self):
        """Update game state"""
        if self.game_over:
            return
        
        # Calculate new head position
        head_y, head_x = self.snake[0]
        dy, dx = self.direction.value
        new_head = (head_y + dy, head_x + dx)
        
        # Check wall collision
        if (new_head[0] <= 0 or new_head[0] >= self.game_height - 1 or
            new_head[1] <= 0 or new_head[1] >= self.game_width - 1):
            self.game_over = True
            return
        
        # Check self collision
        if new_head in self.snake:
            self.game_over = True
            return
        
        # Add new head
        self.snake.insert(0, new_head)
        
        # Check food collision
        if new_head == self.food:
            self.score += 10
            self.place_food()
        else:
            # Remove tail if no food eaten
            self.snake.pop()
    
    def draw_border(self):
        """Draw game border"""
        color = curses.color_pair(4) if curses.has_colors() else 0
        
        # Top and bottom borders
        for x in range(self.game_width):
            self.stdscr.addch(2, x + 1, '-', color)
            self.stdscr.addch(self.game_height + 1, x + 1, '-', color)
        
        # Left and right borders
        for y in range(self.game_height):
            self.stdscr.addch(y + 3, 0, '|', color)
            self.stdscr.addch(y + 3, self.game_width + 1, '|', color)
        
        # Corner pieces
        self.stdscr.addch(2, 0, '+', color)
        self.stdscr.addch(2, self.game_width + 1, '+', color)
        self.stdscr.addch(self.game_height + 1, 0, '+', color)
        self.stdscr.addch(self.game_height + 1, self.game_width + 1, '+', color)
    
    def draw_game(self):
        """Draw the game state"""
        self.stdscr.clear()
        
        # Draw title and score
        title = "SNAKE GAME"
        score_text = f"Score: {self.score}"
        self.stdscr.addstr(0, (self.width - len(title)) // 2, title, 
                          curses.color_pair(3) if curses.has_colors() else curses.A_BOLD)
        self.stdscr.addstr(1, 1, score_text, 
                          curses.color_pair(3) if curses.has_colors() else 0)
        
        # Draw instructions
        instructions = "Controls: Arrow keys/WASD to move, Q to quit"
        if len(instructions) < self.width:
            self.stdscr.addstr(1, self.width - len(instructions) - 1, instructions)
        
        # Draw border
        self.draw_border()
        
        # Draw snake
        snake_color = curses.color_pair(1) if curses.has_colors() else 0
        for i, (y, x) in enumerate(self.snake):
            char = 'O' if i == 0 else 'o'  # Head is 'O', body is 'o'
            try:
                self.stdscr.addch(y + 3, x + 1, char, snake_color)
            except curses.error:
                pass  # Ignore if outside screen bounds
        
        # Draw food
        food_color = curses.color_pair(2) if curses.has_colors() else 0
        try:
            self.stdscr.addch(self.food[0] + 3, self.food[1] + 1, '@', food_color)
        except curses.error:
            pass
        
        # Draw game over message
        if self.game_over:
            game_over_text = "GAME OVER! Press R to restart or Q to quit"
            try:
                self.stdscr.addstr(self.height // 2, 
                                 (self.width - len(game_over_text)) // 2, 
                                 game_over_text, 
                                 curses.color_pair(2) if curses.has_colors() else curses.A_BOLD)
            except curses.error:
                pass
        
        self.stdscr.refresh()
    
    def run(self):
        """Main game loop"""
        while True:
            # Handle input
            if not self.handle_input():
                break
            
            # Update game state
            self.update_game()
            
            # Draw everything
            self.draw_game()
            
            # Add slight delay for smoother gameplay
            time.sleep(0.01)

def main(stdscr):
    """Main function to run the game"""
    try:
        game = SnakeGame(stdscr)
        game.run()
    except KeyboardInterrupt:
        pass  # Clean exit on Ctrl+C

if __name__ == "__main__":
    # Check terminal size
    try:
        import os
        rows, cols = os.popen('stty size', 'r').read().split()
        if int(rows) < 10 or int(cols) < 40:
            print("Terminal too small! Please resize to at least 40x10")
            exit(1)
    except:
        pass  # Skip check on Windows
    
    # Run the game
    try:
        curses.wrapper(main)
        print("Thanks for playing Snake!")
    except Exception as e:
        print(f"Error running game: {e}")
        print("Make sure your terminal supports curses and is large enough (at least 40x10)")