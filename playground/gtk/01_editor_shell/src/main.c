#include "gio/gio.h"
#include "glib-object.h"
#include "glib.h"
#include <stdio.h>
#include <gtk/gtk.h>

struct editor_shell {
	GtkWidget *viewport_label;
	GtkWidget *status_label;
	int click_count;
};

// static void on_test_button_clicked(GtkButton *button, gpointer user_data); 

int main(int argc, char *argv[]) {
	GtkApplication *app;
	struct editor_shell shell = {0};
	int status;

	app = gtk_application_new("imgeditor.playground.editor-shell", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", NULL, &shell);
	status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	return status;
}

// static void on_test_button_clicked(GtkButton *button, gpointer user_data) {
// 	struct editor_shell *shell = user_data;
// 	char text[128];
//
// 	(void)button; // what ?
//
// 	shell->click_count++;
// 	g_snprintf(text, sizeof(text), "Viewport updated %d time(s)", shell->click_count);
// 	gtk_label_set_text(GTK_LABEL(shell->viewport_label), text);
// 	gtk_label_set_text(GTK_LABEL(shell->status_label), "Button clicked");
// }
