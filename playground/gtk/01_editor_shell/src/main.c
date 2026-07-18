#include <gtk/gtk.h>
#include <stdio.h>

struct editor_shell {
	GtkWidget *viewport_label;
	GtkWidget *status_label;
	int click_count;
};

static void on_app_activate(GApplication *app, gpointer user_data);
static GtkWidget *create_viewport(struct editor_shell *shell);
static GtkWidget *create_sidebar(struct editor_shell *shell);
static void on_test_button_clicked(GtkButton *button, gpointer user_data); 
static void on_scale_changed(GtkScale *scale, gpointer user_data);

int main(int argc, char *argv[]) {
	GtkApplication *app;
	struct editor_shell shell = {0};
	int status;
	// why the application id and the flags?
	app = gtk_application_new("imgeditor.playground.editor-shell", G_APPLICATION_DEFAULT_FLAGS);
	// why do we need to do those things in the callback at all?
	g_signal_connect(app, "activate", G_CALLBACK(on_app_activate), &shell);
	// why does it need argc and argv? how are they used?
	status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);
	return status;
}

static void on_scale_changed(GtkScale *scale, gpointer user_data) {
	struct editor_shell *shell = user_data;
	char text[128];
	double value = gtk_range_get_value(GTK_RANGE(scale));
	g_snprintf(text, sizeof(text), "Scale updated to %.1f", value); // why not just snprintf?
	gtk_scale_set_draw_value(scale, TRUE);
	gtk_label_set_text(GTK_LABEL(shell->viewport_label), text);
}

static void on_test_button_clicked(GtkButton *button, gpointer user_data) {
	struct editor_shell *shell = user_data;
	char text[128];

	(void)button; // what ?

	shell->click_count++;
	g_snprintf(text, sizeof(text), "Viewport updated %d time(s)", shell->click_count); // why not just snprintf?
	gtk_label_set_text(GTK_LABEL(shell->viewport_label), text);
	gtk_label_set_text(GTK_LABEL(shell->status_label), "Button clicked");
}

static GtkWidget *create_sidebar(struct editor_shell *shell) {
	GtkWidget *sidebar;
	GtkWidget *title;
	GtkWidget *button;
	GtkWidget *entry;
	GtkWidget *scale;
	const int spacing = 12;
	const int margin = 12;
	const int sidebar_size = 240;
	sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, spacing);
	gtk_widget_set_size_request(sidebar, sidebar_size, -1); // why -1 ?
	gtk_widget_set_margin_top(sidebar, margin);
	gtk_widget_set_margin_bottom(sidebar, margin);
	gtk_widget_set_margin_start(sidebar, margin);
	gtk_widget_set_margin_end(sidebar, margin);
	title = gtk_label_new("Controls");
	gtk_label_set_xalign(GTK_LABEL(title), 0.0f); // why 0.0f
	gtk_box_append(GTK_BOX(sidebar), title);
	button = gtk_button_new_with_label("Test Update");
	// are these signals like "clicked" something pre defined? is there a list of all of them?
	g_signal_connect(button, "clicked", G_CALLBACK(on_test_button_clicked), shell);
	gtk_box_append(GTK_BOX(sidebar), button);
	entry = gtk_entry_new();
	// how to get type event?
	gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "type something here");
	gtk_box_append(GTK_BOX(sidebar), entry);
	scale = gtk_scale_new(GTK_ORIENTATION_HORIZONTAL, gtk_adjustment_new(50, 0, 100, 2, 10, 0));
	g_signal_connect(scale, "value-changed", G_CALLBACK(on_scale_changed), shell);
	for (int i = 0; i <= 10; i++) {
		char markup[4];
		int num = i*10;
		snprintf(markup, sizeof(markup), "%d", i);
		if ((i % 2) == 0) {
			gtk_scale_add_mark(GTK_SCALE(scale), num, GTK_POS_BOTTOM, markup);
		} else {
			gtk_scale_add_mark(GTK_SCALE(scale), num, GTK_POS_TOP, markup);
		}
	}
	gtk_box_append(GTK_BOX(sidebar), scale);
	GtkWidget *btn_scale = gtk_scale_button_new(0, 100, 2, NULL);
	gtk_box_append(GTK_BOX(sidebar), btn_scale);
	shell->status_label = gtk_label_new("No interaction yet");
	gtk_label_set_xalign(GTK_LABEL(shell->status_label), 0.0f); // again why this value ?
	gtk_label_set_selectable(GTK_LABEL(shell->status_label), TRUE);
	gtk_widget_set_valign(shell->status_label, GTK_ALIGN_END); // why doesn't this work here?
	gtk_box_append(GTK_BOX(sidebar), shell->status_label);
	return sidebar;
}

static GtkWidget *create_viewport(struct editor_shell *shell) {
	GtkWidget *frame;
	GtkWidget *box;
	const int spacing = 12;
	const int margin = 12;
	// what is a frame exactly
	frame = gtk_frame_new(NULL); // why no name?
	gtk_widget_set_hexpand(frame, TRUE);
	gtk_widget_set_vexpand(frame, TRUE);
	gtk_widget_set_margin_top(frame, margin);
	gtk_widget_set_margin_bottom(frame, margin);
	gtk_widget_set_margin_start(frame, margin);
	gtk_widget_set_margin_end(frame, margin);
	box = gtk_box_new(GTK_ORIENTATION_VERTICAL, spacing);
	gtk_widget_set_halign(box, GTK_ALIGN_CENTER); // how is it  different from label xalign?
	gtk_widget_set_valign(box, GTK_ALIGN_CENTER);
	gtk_frame_set_child(GTK_FRAME(frame), box);
	shell->viewport_label =gtk_label_new("Viewport placeholder");
	gtk_box_append(GTK_BOX(box), shell->viewport_label);
	return frame;
}

static void on_app_activate(GApplication *app, gpointer user_data) {
	GtkWidget *window;
	GtkWidget *root;
	GtkWidget *content;
	GtkWidget *header;
	struct editor_shell *shell = user_data;
	// what is the difference from a window to an app?
	window = gtk_application_window_new(GTK_APPLICATION(app));
	gtk_window_set_title(GTK_WINDOW(window), "imgeditor playground");
	// gtk_window_set_default_size(GTK_WINDOW(window), 1200, 700);
	header = gtk_header_bar_new();
	gtk_header_bar_set_title_widget(GTK_HEADER_BAR(header), gtk_label_new("01 Editor Shell"));
	gtk_window_set_titlebar(GTK_WINDOW(window), header);
	root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	gtk_window_set_child(GTK_WINDOW(window), root);
	content = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
	gtk_widget_set_hexpand(content, TRUE); // how is it different from valign
	gtk_widget_set_vexpand(content, TRUE);
	gtk_box_append(GTK_BOX(root), content);
	gtk_box_append(GTK_BOX(content), create_viewport(shell)); // viewport
	gtk_box_append(GTK_BOX(content), create_sidebar(shell)); // sidebar
	gtk_window_present(GTK_WINDOW(window)); // can we not call this at all?
}
