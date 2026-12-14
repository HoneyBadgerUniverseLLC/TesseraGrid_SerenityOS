// Copyright (c) 2026 Honey Badger Universe LLC
// SPDX-License-Identifier: MIT
#include <LibCore/StandardPaths.h>
#include <LibCore/Timer.h>
#include <LibGUI/Application.h>
#include <LibGUI/BoxLayout.h>
#include <LibGUI/Button.h>
#include <LibGUI/Icon.h>
#include <LibGUI/InputBox.h>
#include <LibGUI/Menu.h>
#include <LibGUI/Menubar.h>
#include <LibGUI/MessageBox.h>
#include <LibGUI/Painter.h>
#include <LibGUI/Statusbar.h>
#include <LibGUI/Window.h>
#include <LibMain/Main.h>
#include <stdlib.h>
extern "C" {
#include "experiment.h"
}

class Canvas final : public GUI::Widget {
    C_OBJECT(Canvas);

public:
    TG state { };
    Vector<TG> past, future;
    int pattern = -1;
    unsigned rotation = 0;
    bool mirror = false, grid = true, light = false;
    Function<void()> refresh;
    Function<void()> pause;
    void remember()
    {
        if (past.size() >= 64)
            past.remove(0);
        past.append(state);
        future.clear();
    }
    void travel(Vector<TG>& from, Vector<TG>& to)
    {
        pause();
        if (!from.is_empty()) {
            to.append(state);
            state = from.take_last();
        }
        refresh();
    }

private:
    Canvas() = default;
    unsigned brush = 0;
    int hover_x = -1, hover_y = -1;
    bool drawing = false;

    int scale() const { return max(1, min(width() / TG_W, height() / TG_H)); }
    int left() const { return (width() - scale() * TG_W) / 2; }
    int top_edge() const { return (height() - scale() * TG_H) / 2; }
    void paint_event(GUI::PaintEvent& event) override
    {
        GUI::Painter painter(*this);
        painter.add_clip_rect(event.rect());
        painter.fill_rect(rect(), light ? Color(210, 219, 224) : Color(14, 22, 32));
        Color palette[] = { light ? Color(248, 250, 252) : Color(25, 34, 46), light ? Color(12, 111, 90) : Color(98, 224, 179), Color(76, 165, 255), Color(250, 110, 82) };
        TG preview { };
        if (pattern >= 0 && hover_x >= 0)
            stamp(&preview, pattern, hover_x, hover_y, rotation, mirror);
        int s = scale(), size = s - (grid && s >= 5 ? 1 : 0);
        for (int y = 0; y < TG_H; ++y)
            for (int x = 0; x < TG_W; ++x) {
                bool ant = state.mode == TG_ANT && state.ax == (unsigned)x && state.ay == (unsigned)y;
                painter.fill_rect({ left() + x * s, top_edge() + y * s, size, size }, preview.cell[y * TG_W + x] ? Color(242, 159, 50) : ant ? Color(255, 195, 40)
                                                                                                                                             : palette[state.cell[y * TG_W + x]]);
            }
    }
    void draw(GUI::MouseEvent& e, bool first)
    {
        int x = e.x() - left(), y = e.y() - top_edge();
        if (x < 0 || y < 0)
            return;
        x /= scale();
        y /= scale();
        if (x >= TG_W || y >= TG_H)
            return;
        if (first) {
            drawing = true;
            pause();

            remember();
            brush = e.button() == GUI::MouseButton::Secondary ? 0 : (state.cell[y * TG_W + x] + 1) % tg_states(&state);
        }
        if (pattern >= 0 && (e.buttons() & GUI::MouseButton::Primary)) {
            if (first)
                stamp(&state, pattern, x, y, rotation, mirror);
        } else
            tg_set(&state, x, y, brush);
        refresh();
    }
    void mousedown_event(GUI::MouseEvent& e) override
    {
        if (e.button() == GUI::MouseButton::Primary || e.button() == GUI::MouseButton::Secondary)
            draw(e, true);
    }
    void mouseup_event(GUI::MouseEvent&) override { drawing = false; }
    void leave_event(Core::Event&) override
    {
        hover_x = -1;
        drawing = false;
        update();
    }
    void mousemove_event(GUI::MouseEvent& e) override
    {
        if (pattern >= 0) {
            int x = e.x() - left(), y = e.y() - top_edge();
            hover_x = x < 0 || y < 0 || x >= TG_W * scale() || y >= TG_H * scale() ? -1 : x / scale();
            hover_y = y / scale();
            update();
        }
        if (drawing && (e.buttons() & (GUI::MouseButton::Primary | GUI::MouseButton::Secondary)))
            draw(e, false);
    }
};

ErrorOr<int> serenity_main(Main::Arguments args)
{
    auto app = TRY(GUI::Application::create(args));
    auto window = GUI::Window::construct();
    auto icon = TRY(GUI::Icon::try_create_default_icon("app-tesseragrid"sv));
    window->set_icon(icon.bitmap_for_size(16));
    window->set_title("TesseraGrid");
    window->resize(784, 326);
    window->set_minimum_size(600, 250);
    auto root = window->set_main_widget<GUI::Widget>();
    root->set_fill_with_background_color(true);
    root->set_layout<GUI::VerticalBoxLayout>(GUI::Margins { 4 }, 3);
    auto& bar = root->add<GUI::Widget>();
    bar.set_fixed_height(25);
    bar.set_layout<GUI::HorizontalBoxLayout>(GUI::Margins { }, 3);
    auto& board = root->add<Canvas>();
    auto& status = root->add<GUI::Statusbar>();
    auto& g = board.state;
    g.wrap = 1;
    start_model(&g, TG_LIFE);
    int interval = 100;
    auto timer = Core::Timer::create_repeating(interval, [&] {
        tg_step(&g);
        board.refresh();
    });

    auto file = window->add_menu("&File"_string);
    auto sim = window->add_menu("&Simulation"_string);
    auto model = window->add_menu("&Model"_string);
    auto patterns = window->add_menu("&Patterns"_string);
    auto speed = window->add_menu("S&peed"_string);
    auto view = window->add_menu("&View"_string);
    auto help = window->add_menu("&Help"_string);
    auto action = [&](auto& menu, ByteString name, GUI::Shortcut shortcut, Function<void()> fn, bool button = false) {
        auto a = GUI::Action::create(name, shortcut, [fn = move(fn)](auto&) {
            fn();
        });

        menu->add_action(a);
        if (button) {
            auto& b = bar.add<GUI::Button>();
            b.set_text(MUST(String::from_byte_string(name)));
            b.set_action(*a);
        }
        return a.ptr();
    };
    auto run = action(sim, "Run", { Mod_None, Key_Space }, [&] {
        if (timer->is_active()) {
            timer->stop();
        } else {
            board.remember();
            timer->start(interval);
        }
        board.refresh();
    }, true);

    board.refresh = [&] {
        run->set_text(timer->is_active() ? "Pause" : "Run");
        char custom[22] = { };
        int pos = 0;
        for (unsigned mask : { g.birth, g.survival }) {
            if (pos)
                custom[pos++] = '/';
            custom[pos] = pos == 0 ? 'B' : 'S';
            ++pos;
            for (int n = 0; n <= 8; n++)
                if (mask & (1u << n))
                    custom[pos++] = '0' + n;
        }
        status.set_text(MUST(String::formatted("{}  |  {}  |  Gen {}  |  Cells {}  |  {} ms  |  {}  |  {}", models[g.mode], g.mode == TG_CUSTOM ? custom : rules[g.mode], g.generation, g.population, interval, g.wrap || g.mode == TG_ANT ? "Wrap" : "Fixed", board.pattern < 0 ? "Pencil" : names[board.pattern])));
        board.update();
    };
    board.pause = [&] {
        timer->stop();
    };

    auto edit = [&](auto fn) {
        board.pause();
        board.remember();
        fn();
        board.refresh();
    };

    action(sim, "Step", { Mod_None, Key_F2 }, [&] { edit([&] { tg_step(&g); }); }, true);

    action(sim, "Advance generations...", { Mod_Ctrl, Key_G }, [&] {
        board.pause();
        board.refresh();
        int count = 100;

        if (MUST(GUI::InputBox::show_numeric(window, count, 1, 1000, "Advance generations"sv, "Number of steps"sv)) == GUI::Dialog::ExecResult::OK)
            edit([&] {
                for (int i = 0; i < count; ++i)
                    tg_step(&g);
            });
    });
    action(sim, "Undo", { Mod_Ctrl, Key_Z }, [&] { board.travel(board.past, board.future); }, true);

    action(sim, "Redo", { Mod_Ctrl, Key_Y }, [&] { board.travel(board.future, board.past); }, true);

    action(sim, "Reset", { Mod_Ctrl, Key_R }, [&] { edit([&] { start_model(&g, g.mode); }); }, true);

    action(sim, "Random", { Mod_None, Key_R }, [&] { edit([&] { tg_random(&g, arc4random()); }); }, true);

    action(sim, "Clear", { Mod_Ctrl, Key_N }, [&] { edit([&] { tg_clear(&g); }); }, true);

    action(sim, "Edges", { Mod_None, Key_B }, [&] {
        if (g.mode != TG_ANT)
            edit([&] { g.wrap = !g.wrap; });
    }, true);

    for (unsigned i = 0; i < TG_CUSTOM; ++i)
        action(model, i == TG_DAYNIGHT ? "Day && Night" : models[i], { }, [&, i] {
            edit([&] {
                board.pattern = -1;
                start_model(&g, i);
            });
        });

    action(model, "Custom rule...", { Mod_Ctrl, Key_U }, [&] {
        board.pause();
        board.refresh();
        auto text = "B3/S23"_string;
        if (GUI::InputBox::show(window, text, "Enter a birth/survival rule. Nonzero cells become live."sv, "Custom rule"sv) != GUI::Dialog::ExecResult::OK)
            return;
        TG changed = g;
        if (!tg_rule(&changed, text.to_byte_string().characters())) {
            GUI::MessageBox::show(window, "Use B followed by neighbor counts, then /S and survival counts. Use each digit 0 through 8 at most once per group."_string, "Invalid rule"_string);
            return;
        }
        edit([&] {
            g = changed;
        });
    });
    action(patterns, "Pencil", { Mod_None, Key_Escape }, [&] {
        board.pattern = -1;
        board.refresh();
    }, true);

    action(patterns, "Rotate 90 degrees", { Mod_None, Key_T }, [&] {
        board.rotation = (board.rotation + 1) % 4;
        board.update();
    });

    action(patterns, "Mirror", { Mod_None, Key_M }, [&] {
        board.mirror = !board.mirror;
        board.update();
    });

    patterns->add_separator();
    for (unsigned i = 0; i < sizeof(names) / sizeof(*names); ++i)
        action(patterns, names[i], { }, [&, i] {
            board.pause();
            board.pattern = i;
            board.rotation = 0;
            board.mirror = false;
            board.refresh();
        });

    for (int ms : { 1000, 500, 250, 100, 50, 25, 10 })
        action(speed, ByteString::formatted("{} ms", ms), { }, [&, ms] {
            interval = ms;
            if (timer->is_active())
                timer->restart(ms);
            board.refresh();
        });

    action(view, "Toggle grid", { Mod_None, Key_G }, [&] {
        board.grid = !board.grid;
        board.update();
    });

    action(view, "Light / dark board", { Mod_None, Key_L }, [&] {
        board.light = !board.light;
        board.update();
    });

    auto path = [](auto name) {
        return ByteString::formatted("{}/TesseraGrid-{}", Core::StandardPaths::home_directory(), name);
    };

    auto report = [&](bool ok, ByteString const& name) {
        GUI::MessageBox::show(window, MUST(String::formatted("{} {}", ok ? "Wrote" : "Could not access", name)), "TesseraGrid"_string);
    };
    for (int i = 1; i <= 3; ++i) {
        auto name = path(ByteString::formatted("{}.tg", i));
        action(file, ByteString::formatted("Save slot {}", i), { }, [&, name] {
            board.pause();
            board.refresh();
            report(save_board(&g, name.characters(), ByteString::formatted("{}.tmp", name).characters()), name);
        });

        action(file, ByteString::formatted("Load slot {}", i), { }, [&, name] {
            board.pause();
            TG loaded {};
            if (load_board(&loaded, name.characters())) {
                edit([&] {
                    g = loaded;
                    board.pattern = -1;
                });
            } else {
                board.refresh();
                report(false, name);
            }
        });
    }
    file->add_separator();
    for (bool image : { false, true })
        action(file, image ? "Export board (PPM)" : "Export 500 steps (CSV)", { }, [&, image] {
            auto name = path(image ? "board.ppm" : "experiment.csv");
            board.pause();
            board.refresh();
            report(export_data(&g, name.characters(), image), name);
        });

    file->add_action(GUI::CommonActions::make_quit_action([&](auto&) {
        app->quit();
    }));

    action(help, "Controls", { Mod_None, Key_F1 }, [&] {
        GUI::MessageBox::show(window, "Space runs or pauses. F2 advances one generation.\nClick to cycle a cell, drag to paint, right-drag to erase.\nChoose a pattern and click repeatedly to stamp it.\nT rotates, M mirrors, Esc restores the pencil.\nEdges switches fixed and wrapping boundaries. The ant always wraps.\nReset restores the model seed. Undo restores the previous run or edit.\nSave slots and exports replace their files in your home folder.\n\nHoney Badger Universe LLC"_string, "TesseraGrid"_string);
    });

    help->add_action(GUI::CommonActions::make_about_action("TesseraGrid"_string, icon, window));
    board.refresh();
    window->show();
    return app->exec();
}
