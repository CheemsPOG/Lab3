#include "snake_game/app.hpp"

#include <cstdlib>

extern "C" {
#include <stdio.h>

#include "lcd.h"
#include "main.h"
#include "software_timer.h"
#include "touch.h"
}

constexpr App::Rect App::start_button_rect_;
constexpr App::Rect App::up_button_rect_;
constexpr App::Rect App::down_button_rect_;
constexpr App::Rect App::left_button_rect_;
constexpr App::Rect App::right_button_rect_;

App::App()
        : state_(GameState::START_SCREEN),
            current_direction_(Direction::RIGHT),
            pending_direction_(Direction::RIGHT),
            snake_length_(0),
            has_fruit_(false),
            move_tick_counter_(0),
            score_(0) {}

void App::init() {
    state_               = GameState::START_SCREEN;
    current_direction_    = Direction::RIGHT;
    pending_direction_    = Direction::RIGHT;
    snake_length_         = 0;
    has_fruit_            = false;
    move_tick_counter_     = 0;
    score_               = 0;

    srand(HAL_GetTick());
    draw_start_screen();
}

void App::run() {
    bool touched    = touch_IsTouched();
    uint16_t touch_x = 0;
    uint16_t touch_y = 0;
    if (touched) {
        touch_x = touch_GetX();
        touch_y = touch_GetY();
        handle_touch_input(touch_x, touch_y);
    }


    switch (state_) {
        case GameState::START_SCREEN:
            draw_start_screen();
            break;
        case GameState::PLAYING:
            move_tick_counter_++;
            if (move_tick_counter_ >= move_interval_ticks_) {
                move_tick_counter_ = 0;
                advance_snake();
            }
            break;
        case GameState::GAME_OVER:
            break;
        default:
            break;
    }
}

void App::draw_start_screen() {
    static bool drawn = false;
    if (drawn) {
        return;
    }
    lcd_Clear(BLACK);
    lcd_ShowStr(50, 30, (char*)"SNAKE GAME", YELLOW, BLACK, 24, 1);
    lcd_ShowStr(35, 60, (char*)"Touch START to play", WHITE, BLACK, 16, 1);
    lcd_Fill(start_button_rect_.x1, start_button_rect_.y1, start_button_rect_.x2, start_button_rect_.y2, GREEN);
    lcd_ShowStr(90, 120, (char*)"START", BLACK, GREEN, 24, 1);
    drawn = true;
}

void App::draw_controls() {
    // Clear control area first
    lcd_Fill(0, control_area_y_, screen_width_ - 1, screen_height_ - 1, DARKBLUE);

    lcd_Fill(up_button_rect_.x1, up_button_rect_.y1, up_button_rect_.x2, up_button_rect_.y2, BLUE);
    lcd_ShowStr(up_button_rect_.x1 + 20, up_button_rect_.y1 + 5, (char*)"UP", WHITE, BLUE, 16, 1);

    lcd_Fill(down_button_rect_.x1, down_button_rect_.y1, down_button_rect_.x2, down_button_rect_.y2, BLUE);
    lcd_ShowStr(down_button_rect_.x1 + 10, down_button_rect_.y1 + 5, (char*)"DOWN", WHITE, BLUE, 16, 1);

    lcd_Fill(left_button_rect_.x1, left_button_rect_.y1, left_button_rect_.x2, left_button_rect_.y2, BLUE);
    lcd_ShowStr(left_button_rect_.x1 + 5, left_button_rect_.y1 + 15, (char*)"LEFT", WHITE, BLUE, 16, 1);

    lcd_Fill(right_button_rect_.x1, right_button_rect_.y1, right_button_rect_.x2, right_button_rect_.y2, BLUE);
    lcd_ShowStr(right_button_rect_.x1 + 5, right_button_rect_.y1 + 15, (char*)"RIGHT", WHITE, BLUE, 16, 1);
}

void App::draw_playfield() {
    lcd_Fill(playfield_x_, playfield_y_, playfield_x_ + grid_width_ * cell_size_ - 1,
                     playfield_y_ + grid_height_ * cell_size_ - 1, BLACK);
}

void App::draw_game_over() {
    lcd_ShowStr(50, 30, (char*)"GAME OVER", RED, BLACK, 24, 1);
    lcd_ShowStr(35, 60, (char*)"Touch START to retry", WHITE, BLACK, 16, 1);
    lcd_Fill(start_button_rect_.x1, start_button_rect_.y1, start_button_rect_.x2, start_button_rect_.y2, BRRED);
    lcd_ShowStr(90, 120, (char*)"START", WHITE, BRRED, 24, 1);
}

void App::draw_score() {
    char buf[20];
    snprintf(buf, sizeof(buf), "SCORE:%lu", static_cast<unsigned long>(score_));
    lcd_Fill(0, 0, screen_width_ - 1, playfield_y_ - 1, BLACK);
    lcd_ShowStr(10, 0, buf, WHITE, BLACK, 16, 1);
}

void App::reset_game() {
    state_             = GameState::PLAYING;
    score_             = 0;
    move_tick_counter_ = 0;
    current_direction_ = Direction::RIGHT;
    pending_direction_ = Direction::RIGHT;
    snake_length_      = 3;

    draw_playfield();
    draw_controls();
    draw_score();

    int16_t start_x = grid_width_ / 2;
    int16_t start_y = grid_height_ / 2;
    for (uint16_t i = 0; i < snake_length_; ++i) {
        snake_[i] = Point{static_cast<int16_t>(start_x - i), start_y};
        draw_cell(snake_[i], GREEN);
    }

    has_fruit_ = false;
    spawn_fruit();
}

void App::handle_touch_input(uint16_t x, uint16_t y) {
    if (state_ == GameState::START_SCREEN || state_ == GameState::GAME_OVER) {
        if (start_button_rect_.contains(x, y)) {
            reset_game();
        }
        return;
    }

    Direction new_dir;
    bool direction_touched = false;
    if (up_button_rect_.contains(x, y)) {
        new_dir            = Direction::UP;
        direction_touched  = true;
    } else if (down_button_rect_.contains(x, y)) {
        new_dir            = Direction::DOWN;
        direction_touched  = true;
    } else if (left_button_rect_.contains(x, y)) {
        new_dir            = Direction::LEFT;
        direction_touched  = true;
    } else if (right_button_rect_.contains(x, y)) {
        new_dir            = Direction::RIGHT;
        direction_touched  = true;
    }

    if (direction_touched && !is_opposite(new_dir, current_direction_)) {
        pending_direction_ = new_dir;
    }
}

void App::advance_snake() {
    if (state_ != GameState::PLAYING) {
        return;
    }

    if (!has_fruit_) {
        spawn_fruit();
    }

    current_direction_ = pending_direction_;
    Point head        = snake_[0];
    Point next       = head;

    switch (current_direction_) {
        case Direction::UP:
            next.y = (head.y - 1 + grid_height_) % grid_height_;
            break;
        case Direction::DOWN:
            next.y = (head.y + 1) % grid_height_;
            break;
        case Direction::LEFT:
            next.x = (head.x - 1 + grid_width_) % grid_width_;
            break;
        case Direction::RIGHT:
            next.x = (head.x + 1) % grid_width_;
            break;
    }

    if (snake_occupies(next)) {
        state_ = GameState::GAME_OVER;
        draw_game_over();
        return;
    }

    bool ate_fruit = has_fruit_ && next.x == fruit_.x && next.y == fruit_.y;
    Point tail     = snake_[snake_length_ - 1];

    for (int i = static_cast<int>(snake_length_) - 1; i > 0; --i) {
        snake_[i] = snake_[i - 1];
    }
    snake_[0] = next;

    if (ate_fruit) {
        if (snake_length_ < max_snake_length_) {
            snake_[snake_length_] = tail;
            snake_length_++;
        }
        score_++;
        draw_score();
        has_fruit_ = false;
        spawn_fruit();
    } else {
        erase_cell(tail);
    }

    draw_cell(next, GREEN);
}

void App::spawn_fruit() {
    if (snake_length_ >= max_snake_length_) {
        has_fruit_ = false;
        return;
    }

    for (uint16_t attempt = 0; attempt < 1000; ++attempt) {
        Point candidate{static_cast<int16_t>(rand() % grid_width_),
                                        static_cast<int16_t>(rand() % grid_height_)};
        if (!snake_occupies(candidate)) {
            fruit_    = candidate;
            has_fruit_ = true;
            draw_cell(fruit_, RED);
            return;
        }
    }
    has_fruit_ = false;
}

void App::draw_cell(const Point& p, uint16_t color) {
    uint16_t x1 = playfield_x_ + static_cast<uint16_t>(p.x) * cell_size_;
    uint16_t y1 = playfield_y_ + static_cast<uint16_t>(p.y) * cell_size_;
    uint16_t x2 = x1 + cell_size_ - 1;
    uint16_t y2 = y1 + cell_size_ - 1;
    lcd_Fill(x1, y1, x2, y2, color);
}

void App::erase_cell(const Point& p) {
    draw_cell(p, BLACK);
}

bool App::is_opposite(Direction a, Direction b) const {
    return (a == Direction::UP && b == Direction::DOWN) || (a == Direction::DOWN && b == Direction::UP) ||
        (a == Direction::LEFT && b == Direction::RIGHT) || (a == Direction::RIGHT && b == Direction::LEFT);
}

bool App::snake_occupies(const Point& p) const {
    for (uint16_t i = 0; i < snake_length_; ++i) {
        if (snake_[i].x == p.x && snake_[i].y == p.y) {
            return true;
        }
    }
    return false;
}
