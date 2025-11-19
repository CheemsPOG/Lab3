/**
 * @file snake_game/app.hpp
 * @brief Touch-driven snake game application interface
 */

#pragma once

#include <cstdint>

struct Point {
    int16_t x;
    int16_t y;
};

enum class Direction : uint8_t { UP, DOWN, LEFT, RIGHT };
enum class GameState : uint8_t { START_SCREEN, PLAYING, GAME_OVER };

class App {
public:
    App();
    void init();
    void run();

private:
    static constexpr uint16_t screen_width_        = 240;
    static constexpr uint16_t screen_height_       = 320;
    static constexpr uint16_t playfield_x_         = 0;
    static constexpr uint16_t playfield_y_         = 20;
    static constexpr uint16_t playfield_height_    = 220;
    static constexpr uint16_t control_area_y_      = playfield_y_ + playfield_height_;
    static constexpr uint16_t cell_size_           = 10;
    static constexpr uint16_t grid_width_          = screen_width_ / cell_size_;
    static constexpr uint16_t grid_height_         = playfield_height_ / cell_size_;
    static constexpr uint16_t max_snake_length_    = grid_width_ * grid_height_;
    static constexpr uint8_t  move_interval_ticks_ = 3;

    struct Rect {
        uint16_t x1;
        uint16_t y1;
        uint16_t x2;
        uint16_t y2;
        bool contains(uint16_t x, uint16_t y) const {
            return x >= x1 && x <= x2 && y >= y1 && y <= y2;
        }
    };

    static constexpr Rect start_button_rect_{50, 100, 200, 170};
    static constexpr Rect up_button_rect_{80, control_area_y_ + 5, 160, control_area_y_ + 30};
    static constexpr Rect down_button_rect_{80, control_area_y_ + 45, 160, control_area_y_ + 70};
    static constexpr Rect left_button_rect_{10, control_area_y_ + 5, 70, control_area_y_ + 70};
    static constexpr Rect right_button_rect_{170, control_area_y_ + 5, 230, control_area_y_ + 70};

    void draw_start_screen();
    void draw_controls();
    void draw_playfield();
    void draw_game_over();
    void draw_score();
    void reset_game();
    void handle_touch_input(uint16_t x, uint16_t y);
    void advance_snake();
    void spawn_fruit();
    void draw_cell(const Point& p, uint16_t color);
    void erase_cell(const Point& p);
    bool is_opposite(Direction a, Direction b) const;
    bool snake_occupies(const Point& p) const;

    GameState state_;
    Direction current_direction_;
    Direction pending_direction_;
    Point snake_[max_snake_length_];
    uint16_t snake_length_;
    Point fruit_;
    bool has_fruit_;
    uint8_t move_tick_counter_;
    uint32_t score_;
};
