// The launcher's About page: the version, who made it (with a button to the
// author's GitHub page) and the credits, one per line. Built like recompui's
// prompts (lib/RecompFrontend/recompui/src/composites/ui_prompt.cpp): a
// context of its own over the launcher, made the first time it's opened. The
// README's Credits section is the long version; the licenses folder has the
// third-party license notices.
#include <string>

#include "SDL.h"

#include "recompui/recompui.h"
#include "elements/ui_button.h"
#include "elements/ui_element.h"
#include "elements/ui_label.h"
#include "librecomp/game.hpp"

#include "snp_about.h"

namespace {
    const char* const author_url = "https://github.com/wootbeer";

    const char* const credits[] = {
        "N64Recomp and N64ModernRuntime by Mr-Wiseguy and contributors",
        "RT64, the renderer, by Dario and contributors",
        "RecompFrontend, the launcher and menus, by the N64Recomp contributors",
        "The English translation by Zoinkity",
        "Mouse Injector's Sin and Punishment driver by Carnivorous",
        "CRT filter after Timothy Lottes, LCD filter after Gigaherz",
        "Rice texture pack hashing after RT64, GlideN64 and Rice Video",
        "spimdisasm, rabbitizer and n64sym, for finding the game's functions",
        "Steam artwork from SteamGridDB",
        "Fonts: Exo 2, and Dela Gothic One for the icon",
    };

    recompui::ContextId about_context = recompui::ContextId::null();
    recompui::Button* close_button = nullptr;

    void hide_about() {
        recompui::hide_context(about_context);
    }

    void create_about() {
        using namespace recompui;
        ContextId prev_context = try_close_current_context();
        about_context = create_context();
        about_context.open();

        Element* window = about_context.create_element<Element>(about_context.get_root_element());
        window->set_display(Display::Flex);
        window->set_flex_direction(FlexDirection::Column);
        window->set_background_color(theme::color::Transparent);

        Element* overlay = about_context.create_element<Element>(window);
        overlay->set_background_color(theme::color::BGOverlay);
        overlay->set_position(Position::Absolute);
        overlay->set_top(0);
        overlay->set_right(0);
        overlay->set_bottom(0);
        overlay->set_left(0);

        Element* wrapper = about_context.create_element<Element>(window);
        wrapper->set_display(Display::Flex);
        wrapper->set_position(Position::Absolute);
        wrapper->set_top(0);
        wrapper->set_right(0);
        wrapper->set_bottom(0);
        wrapper->set_left(0);
        wrapper->set_align_items(AlignItems::Center);
        wrapper->set_justify_content(JustifyContent::Center);

        Element* content = about_context.create_element<Element>(wrapper);
        content->set_display(Display::Flex);
        content->set_position(Position::Relative);
        content->set_flex(1.0f, 1.0f);
        content->set_flex_basis(100, Unit::Percent);
        content->set_flex_direction(FlexDirection::Column);
        content->set_width(100, Unit::Percent);
        content->set_max_width(760, Unit::Dp);
        content->set_max_height(90, Unit::Percent);
        content->set_height_auto();
        content->set_margin_auto();
        content->set_border_width(theme::border::width, Unit::Dp);
        content->set_border_radius(theme::border::radius_lg, Unit::Dp);
        content->set_border_color(theme::color::WhiteA20);
        content->set_background_color(theme::color::ModalOverlay);

        Label* title = about_context.create_element<Label>(content, "Sin and Punishment Recompiled", LabelStyle::Large);
        title->set_margin(24, Unit::Dp);
        title->set_margin_bottom(10, Unit::Dp);

        Label* byline = about_context.create_element<Label>(content,
            "Version " + recomp::get_project_version().to_string() + "  ·  by wootbeer", LabelStyle::Normal);
        byline->set_margin_left(24, Unit::Dp);
        byline->set_margin_right(24, Unit::Dp);
        byline->set_margin_bottom(16, Unit::Dp);

        // The credits scroll if the window is short.
        Element* list = about_context.create_element<Element>(content);
        list->set_display(Display::Flex);
        list->set_flex_direction(FlexDirection::Column);
        list->set_flex(1.0f, 1.0f);
        list->set_overflow_y(Overflow::Auto);
        list->set_padding_left(24, Unit::Dp);
        list->set_padding_right(24, Unit::Dp);
        list->set_gap(6, Unit::Dp);

        Label* heading = about_context.create_element<Label>(list, "Credits", LabelStyle::Normal);
        heading->set_margin_bottom(4, Unit::Dp);
        for (const char* credit : credits) {
            about_context.create_element<Label>(list, credit, LabelStyle::Small);
        }
        Label* notes = about_context.create_element<Label>(list,
            "The full credits are in README.md, and the libraries' licenses in the licenses folder. "
            "Sin and Punishment is Nintendo's and Treasure's: this is a fan project, played with your own copy of the game.",
            LabelStyle::Small);
        notes->set_margin_top(12, Unit::Dp);
        notes->set_margin_bottom(16, Unit::Dp);

        Element* controls = about_context.create_element<Element>(content);
        controls->set_display(Display::Flex);
        controls->set_flex_direction(FlexDirection::Row);
        controls->set_as_navigation_container(NavigationType::Horizontal);
        controls->set_justify_content(JustifyContent::SpaceBetween);
        controls->set_align_items(AlignItems::Center);
        controls->set_padding(24, Unit::Dp);
        controls->set_border_top_width(theme::border::width, Unit::Dp);
        controls->set_border_top_color(theme::color::BorderSoft);

        Button* github = about_context.create_element<Button>(controls, "GitHub page", ButtonStyle::Secondary);
        github->set_min_width(185.0f, Unit::Dp);
        github->set_white_space(WhiteSpace::Nowrap);
        github->add_pressed_callback([] { SDL_OpenURL(author_url); });

        close_button = about_context.create_element<Button>(controls, "Close", ButtonStyle::Tertiary);
        close_button->set_min_width(185.0f, Unit::Dp);
        close_button->add_pressed_callback(hide_about);

        about_context.set_autofocus_element(close_button);
        about_context.close();
        if (prev_context != ContextId::null()) {
            prev_context.open();
        }
    }
}

void snp::open_about() {
    if (about_context == recompui::ContextId::null()) {
        create_about();
    }
    if (!recompui::is_context_shown(about_context)) {
        recompui::show_context(about_context, "");
    }
}
