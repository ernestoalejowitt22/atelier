// SPDX-License-Identifier: GPL-3.0-or-later

#include "gui.hpp"

#include "../log.hpp"
#include "../version.hpp"

#include <gdk/gdk.h>
#include <glib.h>
#include <gtk/gtk.h>

#include <cstddef>
#include <cstring>
#include <functional>
#include <string>
#include <utility>

namespace atelier::gui {
namespace {

struct RunContext {
    RuntimeOptions               opts;
    std::function<int()>         batch_fn;
    GtkApplication*              app      = nullptr;
    GtkWindow*                   splash   = nullptr;
    GtkProgressBar*              progress = nullptr;
    GtkLabel*                    status   = nullptr;
    unsigned                     step     = 0;
};

void splash_apply_phase(RunContext* ctx) {
    static const struct {
        const char* line;
        double      fraction;
    } phases[] = {
        {"Starting…",           0.12},
        {"Loading core…",       0.35},
        {"Loading resources…",  0.62},
        {"Preparing workspace…", 0.92},
    };

    if (ctx->step >= std::size(phases)) {
        return;
    }

    gtk_progress_bar_set_fraction(ctx->progress, phases[ctx->step].fraction);
    gtk_label_set_label(ctx->status, phases[ctx->step].line);
    ++ctx->step;
}

void present_main_window(GtkApplication* app, const RuntimeOptions& opts) {
    GtkWidget* window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), Version::name.data());
    gtk_window_set_default_size(GTK_WINDOW(window), 960, 600);

    GtkWidget* header = gtk_header_bar_new();
    gtk_header_bar_set_title_widget(GTK_HEADER_BAR(header),
                                    gtk_label_new(Version::full_name.data()));
    gtk_header_bar_set_show_title_buttons(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 24);
    gtk_widget_set_margin_bottom(box, 24);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);

    GtkWidget* hint =
        gtk_label_new("Workspace ready — image engine not wired yet.");
    gtk_widget_set_halign(hint, GTK_ALIGN_START);
    gtk_label_set_wrap(GTK_LABEL(hint), TRUE);

    gtk_box_append(GTK_BOX(box), hint);

    if (!opts.filenames.empty()) {
        std::string msg = "Files requested at startup: ";
        for (std::size_t i = 0; i < opts.filenames.size(); ++i) {
            if (i) {
                msg += ", ";
            }
            msg += opts.filenames[i].string();
        }
        GtkWidget* files_label = gtk_label_new(msg.c_str());
        gtk_widget_set_halign(files_label, GTK_ALIGN_START);
        gtk_label_set_wrap(GTK_LABEL(files_label), TRUE);
        gtk_box_append(GTK_BOX(box), files_label);
    }

    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_present(GTK_WINDOW(window));
    gdk_notify_startup_complete();
}

gboolean splash_tick(gpointer user_data) {
    auto* ctx = static_cast<RunContext*>(user_data);

    if (ctx->step < 4) {
        splash_apply_phase(ctx);
        return G_SOURCE_CONTINUE;
    }

    if (ctx->splash) {
        gtk_window_destroy(ctx->splash);
        ctx->splash   = nullptr;
        ctx->progress = nullptr;
        ctx->status   = nullptr;
    }

    present_main_window(ctx->app, ctx->opts);

    const int batch_rc = ctx->batch_fn ? ctx->batch_fn() : EXIT_SUCCESS;
    if (ctx->opts.quit) {
#if GLIB_CHECK_VERSION(2, 74, 0)
        g_application_set_exit_status(G_APPLICATION(ctx->app), batch_rc);
#else
        (void)batch_rc;
#endif
        g_application_quit(G_APPLICATION(ctx->app));
    }

    return G_SOURCE_REMOVE;
}

void run_headless_gui_flow(RunContext* ctx) {
    present_main_window(ctx->app, ctx->opts);
    const int batch_rc = ctx->batch_fn ? ctx->batch_fn() : EXIT_SUCCESS;
    if (ctx->opts.quit) {
#if GLIB_CHECK_VERSION(2, 74, 0)
        g_application_set_exit_status(G_APPLICATION(ctx->app), batch_rc);
#else
        (void)batch_rc;
#endif
        g_application_quit(G_APPLICATION(ctx->app));
    }
}

void on_activate(GtkApplication* gtk_app, gpointer user_data) {
    auto* ctx = static_cast<RunContext*>(user_data);
    ctx->app  = gtk_app;

    if (ctx->opts.no_splash) {
        g_idle_add(
            +[](gpointer data) -> gboolean {
                run_headless_gui_flow(static_cast<RunContext*>(data));
                return G_SOURCE_REMOVE;
            },
            ctx);
        return;
    }

    GtkWidget* splash = gtk_window_new();
    gtk_window_set_title(GTK_WINDOW(splash), Version::name.data());
    gtk_window_set_default_size(GTK_WINDOW(splash), 440, 160);
    gtk_window_set_resizable(GTK_WINDOW(splash), FALSE);
    gtk_window_set_deletable(GTK_WINDOW(splash), FALSE);
    gtk_window_set_modal(GTK_WINDOW(splash), TRUE);

    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_top(box, 22);
    gtk_widget_set_margin_bottom(box, 22);
    gtk_widget_set_margin_start(box, 26);
    gtk_widget_set_margin_end(box, 26);

    GtkWidget* title = gtk_label_new(Version::full_name.data());

    GtkWidget* progress = gtk_progress_bar_new();
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress), FALSE);

    GtkWidget* status = gtk_label_new("…");
    gtk_widget_set_halign(status, GTK_ALIGN_START);

    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), progress);
    gtk_box_append(GTK_BOX(box), status);

    gtk_window_set_child(GTK_WINDOW(splash), box);
    gtk_application_add_window(gtk_app, GTK_WINDOW(splash));
    gtk_window_present(GTK_WINDOW(splash));

    ctx->splash   = GTK_WINDOW(splash);
    ctx->progress = GTK_PROGRESS_BAR(progress);
    ctx->status   = GTK_LABEL(status);
    ctx->step     = 0;

    splash_apply_phase(ctx);

    g_timeout_add(95, splash_tick, ctx);
}

void on_shutdown(GApplication*, gpointer user_data) {
    delete static_cast<RunContext*>(user_data);
}

}  // namespace

void libs_init() {
    log::debug("gui: libs_init (GTK module loaded)");
}

int run(const RuntimeOptions& opts, const std::function<int()>& batch_fn,
        int argc, char** argv) {
    auto* ctx    = new RunContext;
    ctx->opts    = opts;
    ctx->batch_fn = batch_fn;

#if GLIB_CHECK_VERSION(2, 74, 0)
    const GApplicationFlags app_flags = static_cast<GApplicationFlags>(
        G_APPLICATION_NON_UNIQUE | G_APPLICATION_DEFAULT_FLAGS);
#else
    const GApplicationFlags app_flags = G_APPLICATION_NON_UNIQUE;
#endif

    GtkApplication* app = gtk_application_new("org.atelier.Atelier", app_flags);

    g_signal_connect(app, "activate", G_CALLBACK(on_activate), ctx);
    g_signal_connect(app, "shutdown", G_CALLBACK(on_shutdown), ctx);

    const int status =
        g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}

}  // namespace atelier::gui
