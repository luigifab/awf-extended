/**
 * Forked  M/10/03/2020
 * Updated S/02/01/2027
 *
 * Copyright 2020-2027 | Fabrice Creuzot (luigifab) <code~luigifab~fr>
 * https://github.com/luigifab/awf-extended
 * https://www.luigifab.fr/gtkqt/awf-extended
 *
 * Forked from
 *  Copyright 2011-2017 | Valère Monseur (valr) <valere.monseur~ymail~com>
 *  https://github.com/valr/awf
 *
 * Forked from
 *  AWF is originally based on the code from The Widget Factory
 *  created by Richard Stellingwerff <remenic~gmail~com>
 *
 * This program is free software, you can redistribute it or modify
 * it under the terms of the GNU General Public License (GPL) as published
 * by the free software foundation, either version 3 of the license, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but without any warranty, without even the implied warranty of
 * merchantability or fitness for a particular purpose. See the
 * GNU General Public License (GPL) for more details.
 *
 *
 * Translations update:
 *  https://github.com/GNOME/gtk/blob/4.25.1/po/fr.po
 *  xgettext --keyword=_app -d awf -o src/awf.pot -k_ -s src/awf-*.c*
 *  msgmerge src/po/fr.po src/awf.pot -o src/po/fr.po
 *  msgfmt src/po/fr.po -o /usr/share/locale/fr/LC_MESSAGES/awf-adw.mo
 *
 * Tested with build.sh (via VirtualBox 7) with:
 *  Debian Testing 64                  (1536 MB) GTK 4.24 + ADWAITA 1.10 + GLIB 2.90 + Pango 1.58
 *  Fedora Rawhide 64                  (1536 MB) GTK 4.25 + ADWAITA 1.10 + GLIB 2.91 + Pango 1.59
 *  Ubuntu 26.04 Resolute Raccoon 64   (4096 MB) GTK 4.22 + ADWAITA 1.9  + GLIB 2.87 + Pango 1.56
 *  Ubuntu 25.10 Questing Quokka 64    (4096 MB) GTK 4.20 + ADWAITA 1.8  + GLIB 2.86 + Pango 1.56
 *  Ubuntu 25.04 Plucky Puffin 64      (4096 MB) GTK 4.18 + ADWAITA 1.7  + GLIB 2.84 + Pango 1.56
 *
 * Compare awf-gtk4 with awf-adw:
 *  diff -U0 --color=always --ignore-all-space --ignore-blank-lines -I GETTEXT_PACKAGE -I _application_window_ -I _header_bar_pack_ code/gtk-awf/src/awf-gtk4.c code/gtk-awf/src/awf-adw.c | sed -e '/\*  Ubuntu/d' -e 's/\x1b\[31m/\x1b[36m/g' -e 's/\x1b\[36m\(@@.*@@\)/\x1b[37m\1/g' | most
 *  it replaces: red by cyan + cyan for @@ lines with white
 *
 * This source file is working with GTK 4.8+ and Adwaita 1.2+ and GLIB 2.68+ (2.66 like GTK 4.8.0, 2.68 for g_string_replace)
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <gdk/gdk.h>
#include <getopt.h>
#include <glib/gi18n.h>
#include <glib/gprintf.h>
#include <glib/gstdio.h>
#include <gtk/gtk.h>
#include <adwaita.h>
#include <locale.h>
#if defined (G_OS_WIN32)
	#undef _WIN32_WINNT
	#undef WINVER
	#define _WIN32_WINNT 0x0501
	#define WINVER 0x0501
	#include <windows.h>
	#include <gdk/win32/gdkwin32.h>
#elif defined (WITH_LIBNOTIFY)
	#include <libnotify/notify.h>
#endif
#if defined (G_OS_UNIX)
	#include <glib-unix.h>
#endif
#pragma GCC diagnostic pop

#define GTK_DIRNAME "gtk-4.0"
#define GETTEXT_PACKAGE "awf-adw"
#define BOXH (gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0))
#define BOXV (gtk_box_new (GTK_ORIENTATION_VERTICAL, 0))
#define SEPH (gtk_separator_new (GTK_ORIENTATION_HORIZONTAL))
#define SEPV (gtk_separator_new (GTK_ORIENTATION_VERTICAL))
#define PANEH (gtk_paned_new (GTK_ORIENTATION_HORIZONTAL))
#define PANEV (gtk_paned_new (GTK_ORIENTATION_VERTICAL))

// AdwToolbarView or GtkBox
#if !ADW_CHECK_VERSION (1,4,0)
	#define ADW_TOOLBAR_VIEW GTK_BOX
	#define adw_toolbar_view_new() BOXV
	#define adw_toolbar_view_add_top_bar gtk_box_append
	#define adw_toolbar_view_add_bottom_bar gtk_box_append
	#define adw_toolbar_view_set_content(x, y) (gtk_widget_set_vexpand(y, TRUE), gtk_box_append(x, y))
#endif

// Test.Open instead of <AWF>/Test/Open for GTK 4.25+
#define AWF_OPEN "Test.Open"
#define AWF_SAVE "Test.Save"
#define AWF_REFR "Test.Refresh"
#define AWF_RECE "Test.Recent"
#define AWF_CALE "Test.Calendar"
#define AWF_SCAL "Test.Scales"
#define AWF_PROP "Test.Properties"
#define AWF_PRSE "Test.PrintSetup"
#define AWF_PRIN "Test.Print"
#define AWF_MCUT "Test.More.Cut"
#define AWF_MCOP "Test.More.Copy"
#define AWF_MPAS "Test.More.Paste"
#define AWF_CLOS "Test.Close"
#define AWF_QUIT "Test.Quit"
#define AWF_INSP "Test.Inspector"
#define AWF_ABOU "Test.About"

#define AWF_ACCEL_OPEN "<Control>O"
#define AWF_ACCEL_SAVE "<Control>S"
#define AWF_ACCEL_REFR "F5"
#define AWF_ACCEL_RECE NULL
#define AWF_ACCEL_CALE NULL
#define AWF_ACCEL_SCAL NULL
#define AWF_ACCEL_PROP "<Alt>Return"
#define AWF_ACCEL_PRSE "<Control><Shift>P"
#define AWF_ACCEL_PRIN "<Control>P"
#define AWF_ACCEL_MCUT "<Control>X"
#define AWF_ACCEL_MCOP "<Control>C"
#define AWF_ACCEL_MPAS "<Control>V"
#define AWF_ACCEL_CLOS "<Control>W"
#define AWF_ACCEL_QUIT "<Control>Q"
#define AWF_ACCEL_INSP "F12"
#define AWF_ACCEL_ABOU "F1"

// @see https://stackoverflow.com/a/10018581/2980105
#define _app(x) dgettext(GETTEXT_PACKAGE, x)
#define _gtk(x) dgettext("gtk40", x)

// global variables
static gboolean awf_debug = FALSE;
static gboolean awf_trace = FALSE;
static gboolean awf_brkps = FALSE;
static GHashTable *hash_system_theme = NULL;
static GHashTable *hash_user_theme = NULL;
static GList *list_system_theme = NULL;
static GList *list_user_theme = NULL;
static GMenu *menuwrap = NULL;
static GtkWidget *headerbar = NULL, *menubar = NULL, *scroll = NULL;
static GtkWidget *window = NULL, *toolbar = NULL, *toolbarentry = NULL, *statusbar = NULL;
static GtkWidget *headbarIconLeft = NULL, *headbarIconRight = NULL, *button15 = NULL, *button16 = NULL, *treescroll = NULL;
static GtkWidget *progress1 = NULL, *progress2 = NULL, *progress3 = NULL, *progress4 = NULL, *progress8 = NULL, *progress9 = NULL;
static GtkWidget *scale1 = NULL, *scale2 = NULL, *scale3 = NULL, *scale4 = NULL, *scale5 = NULL, *scale6 = NULL;
static GtkWidget *levelbar1 = NULL, *levelbar2 = NULL, *levelbar3 = NULL, *levelbar4 = NULL;
static GtkWidget *levelbar5 = NULL, *levelbar6 = NULL, *levelbar7 = NULL, *levelbar8 = NULL;
static GtkWidget *notebook1 = NULL, *notebook2 = NULL, *notebook3 = NULL, *notebook4 = NULL;
static int current_direction        = 0; // GTK_TEXT_DIR_NONE
static gchar *current_theme         = NULL;
static gchar *opt_theme             = NULL;
static gchar *opt_screenshot        = NULL;
static gboolean allow_update_values = TRUE;
static gboolean must_save_accels    = FALSE;

// global functions
static gchar* get_versions();
static void awf_load_themes(GHashTable* hashtable, gchar *directory);
static inline int awf_sort(gconstpointer a, gconstpointer b);
static void notify_updated_gtktheme(GSettings *settings, gchar *key);
static void update_text_direction(int direction);
static void update_theme(gchar *newTheme);
static void update_color_button(GtkWidget *button);
static void update_statusbar(gchar *message);
static void update_values(GtkRange *range);
static void update_widgets();
static void update_marks(GtkScale *scale, gboolean value, int position);
static void clear_entry(GtkEntry *entry);
static void apply_natural_size();
static void display_notification();
static void find_and_update_labels(GtkWidget *widget);
static gboolean find_and_check_menuradio(GMenuModel *model, gchar *search);
static gboolean on_sighup(void *data);
static gboolean take_screenshot(void *reloaded);
static void create_window(GtkApplication *app);
static GPtrArray* create_widgets(GtkWidget *root);
static void add_to(GtkWidget *root, GtkWidget *widget, gboolean expand, gboolean fill, guint padding, guint spacing);
static void create_toolbar(GtkWidget *root);
static void create_entries(GtkWidget *root);
static void create_spinbuttons(GtkWidget *root);
static void create_checkbuttons(GtkWidget *root);
static void create_radiobuttons(GtkWidget *root);
static void create_otherbuttons(GtkWidget *root1, GtkWidget *root2, GtkWidget *root3, GtkWidget *root4, GtkWidget *root5);
static void create_progressbars(GtkWidget *root1, GtkWidget *root2, GtkWidget *root3, GtkWidget *root4);
static void create_labels(GtkWidget *root);
static void create_spinners(GtkWidget *root);
static void create_expander(GtkWidget *root);
static void create_frames(GtkWidget *root1, GtkWidget *root2);
static void create_notebooks(GtkWidget *root1, GtkWidget *root2);
static void create_notebook_tab(GtkWidget *notebook, gchar *text, GtkWidget *content, gboolean close);
static void create_treeview(GtkWidget *root);
static void create_treeview_row(GtkTreeStore *store, int a, gboolean b, gchar *c, gdouble d, gchar *e, gchar *f);
static void create_scales(GtkWidget *notebook, gchar *text, int position);
static GtkWidget* create_horizontal_scale(gdouble value, gboolean draw, gboolean inverted, int position);
static GtkWidget* create_vertical_scale(gdouble value, gboolean draw, gboolean inverted, int position);
static void create_traditional_menubar(GtkApplication *app, GMenu *root);
static void create_menu_themes(GMenu *menu, GList *list, gboolean system);
static void create_menuitem_radio(GMenu *menu, gchar *text, gboolean free1, gchar *group, gboolean free2);
static void create_menuitem(GtkApplication *app, GMenu *menu, gchar *text, gboolean dsb, gchar *acl, gchar *kmp, gchar *icon, GCallback function);
static void activate_action(GSimpleAction *action, GVariant *parameter, gpointer data);
static void accels_load(GtkApplication *app);
static gboolean accels_keypad(GtkEventControllerKey *controller, guint keyval, guint keycode, GdkModifierType state, gpointer data);
static gboolean accels_change(GtkEventControllerKey *controller, guint keyval, guint keycode, GdkModifierType state, gpointer data);
static void accels_attach(GtkWidget *widget);
static void accels_dialog(GListModel *list, guint position, guint removed, guint added, gpointer app);
static void accels_save();
static void dialog_open();
static void dialog_save();
static void dialog_message();
static void dialog_page_setup();
static void dialog_print();
static void dialog_about();
static void dialog_inspector();
static void dialog_calendar();
static void dialog_scales();
static void show_dialog(GtkWidget *content, int width);
static gboolean on_scrolltabs(GtkEventControllerScroll *event, double dx, double dy, GtkWidget *widget);
static gboolean on_scrolltoolbar(GtkEventControllerScroll *event, double dx, double dy, GtkWidget *widget);


// run run run

int main(int argc, gchar **argv) {

	awf_debug = (g_getenv("AWF_DEBUG") != NULL) && (strcmp(g_getenv("AWF_DEBUG"), "0") != 0);
	awf_trace = (g_getenv("AWF_TRACE") != NULL) && (strcmp(g_getenv("AWF_TRACE"), "0") != 0);
	#if ADW_CHECK_VERSION (1,4,0)
		awf_brkps = (g_getenv("AWF_BREAKPOINTS") == NULL) || (strcmp(g_getenv("AWF_BREAKPOINTS"), "0") != 0);
	#endif

	current_theme = g_strdup("auto");
	opt_theme     = g_strdup("auto");

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m main()\n");

	#if defined (G_OS_WIN32)
		// enable console on Windows
		if ((awf_debug || awf_trace || (argc > 1)) && AttachConsole(ATTACH_PARENT_PROCESS)) {
			SetConsoleOutputCP(CP_UTF8);
			if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_UNKNOWN)
				freopen("CONOUT$", "w", stdout);
			if (GetFileType(GetStdHandle(STD_ERROR_HANDLE)) == FILE_TYPE_UNKNOWN)
				freopen("CONOUT$", "w", stderr);
		}

		// enable ANSI/VT colors on Windows
		#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
		#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
		#endif
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD mode = 0;
		if ((hOut != INVALID_HANDLE_VALUE) && GetConsoleMode(hOut, &mode))
			SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	#endif

	int opt = 0, status = 0;
	hash_system_theme = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
	hash_user_theme   = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
	GList *iterator = NULL;
	gchar *directory;

	#if defined (G_OS_WIN32)
		gchar *prefix = g_win32_get_package_installation_directory_of_module(NULL);
		directory = g_build_filename(prefix, "share", "glib-2.0", "schemas", NULL);
		g_setenv("GSETTINGS_SCHEMA_DIR", directory, TRUE);
		g_free(directory);
		// disable autolaunch of dbus session
		if (!g_getenv("DBUS_SESSION_BUS_ADDRESS"))
			g_setenv("DBUS_SESSION_BUS_ADDRESS", "", TRUE);
	#endif

	// load available system themes (/usr/local/share/themes && /usr/share/themes)
	const char *const *dirs = g_get_system_data_dirs();
	for (opt = 0; dirs[opt]; opt++) {
		directory = g_build_filename(dirs[opt], "themes", NULL);
		awf_load_themes(hash_system_theme, directory);
		g_free(directory);
	}

	g_hash_table_replace(hash_system_theme, g_strdup("Adwaita"), g_strdup("Adwaita")); // bolos
	g_hash_table_replace(hash_system_theme, g_strdup("Adwaita-dark"), g_strdup("Adwaita-dark")); // bolos
	g_hash_table_remove(hash_system_theme, "Default");
	g_hash_table_remove(hash_system_theme, "Emacs");
	list_system_theme = g_list_sort(g_hash_table_get_keys(hash_system_theme), (GCompareFunc) awf_sort);

	// load available user themes (<home>/.local/share/themes && <home>/.themes)
	directory = g_build_filename(g_get_user_data_dir(), "themes", NULL);
	awf_load_themes(hash_user_theme, directory);
	g_free(directory);

	directory = g_build_filename(g_get_home_dir(), ".themes", NULL);
	awf_load_themes(hash_user_theme, directory);
	g_free(directory);

	list_user_theme = g_list_sort(g_hash_table_get_keys(hash_user_theme), (GCompareFunc) awf_sort);

	// gtk/awf locale
	setlocale(LC_ALL, "");
	#if defined (G_OS_WIN32)
		directory = g_build_filename(prefix, "share", "locale", NULL);
		bindtextdomain(GETTEXT_PACKAGE, directory);
		g_free(directory);
		g_free(prefix);
	#else
		bindtextdomain(GETTEXT_PACKAGE, LOCALEDIR);
	#endif
	bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
	textdomain(GETTEXT_PACKAGE);

	// init
	static struct option options[] = {
		{"help",        no_argument, NULL, 'x'},
		{"help-all",    no_argument, NULL, 'x'},
		{"help-gapplication", no_argument, NULL, 'x'},
		{"version",     no_argument, NULL, 'v'},
		{"list",        no_argument, NULL, 'l'},
		{"theme",       required_argument, NULL, 't'},
		{"screenshot",  required_argument, NULL, 's'},
		{"ltr",         no_argument, NULL, 'y'},
		{"rtl",         no_argument, NULL, 'z'},
		{NULL, 0, NULL, 0}
	};

	gchar *t1, *t2, *t3;
	while ((opt = getopt_long(argc, argv, "-hvlt:s:", options, NULL)) != -1) {
		switch (opt) {
			// --version -v
			case 'v':
				g_printf("%s\n", VERSION);
				return status;
			// --list -l
			case 'l':
				for (iterator = list_system_theme; iterator; iterator = iterator->next) {
					if (!g_hash_table_lookup(hash_user_theme, iterator->data))
						g_printf("%s\n", (gchar*) iterator->data);
				}
				for (iterator = list_user_theme; iterator; iterator = iterator->next) {
					g_printf("%s\n", (gchar*) iterator->data);
				}
				return status;
			// --theme <theme> -t <theme>
			case 't':
				if (g_hash_table_lookup(hash_system_theme, optarg) || g_hash_table_lookup(hash_user_theme, optarg)) {
					g_unsetenv("GTK_THEME");
					g_free(opt_theme);
					opt_theme = g_strdup(optarg);
				}
				else {
					g_printf("\033[1;31m[warn]\033[00m unknown theme: %s\n", optarg);
				}
				break;
			// --screenshot <filename> -s <filename>
			case 's':
				opt_screenshot = g_strdup(optarg);
				break;
			// --ltr
			case 'y':
				current_direction = 1; // GTK_TEXT_DIR_LTR
				break;
			// --rtl
			case 'z':
				current_direction = 2; // GTK_TEXT_DIR_RTL
				break;
			// --help (via GtkApplication, supported by GTK 4.x)
			case 'x':
				break;
			// -h
			case 'h':
			default:
				g_printf("%s\n\n  %s %s\n  %s %s\n  %s %s\n  %s %s\n  %s %s\n  %s %s\n\n%s\n",
					t1 = g_strdup_printf(_app("A widget factory - GTK %d.%d Adwaita %d.%d"), GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION),
					"-v            ", _app("Show version number."),
					"-l            ", _app("List available themes."),
					"-t <theme>    ", _app("Run with the specified theme."),
					"-s <filename> ", t2 = g_strdup_printf(_app("Run and save a screenshot on %s (PNG)."), "SIGHUP"),
					"--ltr         ", _app("Run with text from left to right (Left-To-Right)."),
					"--rtl         ", _app("Run with text from right to left (Right-To-Left)."),
					t3 = get_versions()
				);
				g_free(t1);
				g_free(t2);
				g_free(t3);
				return ((opt == '?') || (opt == 1)) ? 1 : status;
		}
	}

	// create and show window
	gboolean gtkThemeFaked = FALSE;
	if (!g_getenv("GTK_THEME")) {
		// @see https://github.com/GNOME/libadwaita/blob/main/src/adw-style-manager.c#L454
		// libadwaita skips Adwaita-empty and its stylesheet when GTK_THEME is set
		g_setenv("GTK_THEME", "Default", TRUE);
		gtkThemeFaked = TRUE;
	}

	AdwApplication *app = adw_application_new("fr.luigifab.awfadw", G_APPLICATION_NON_UNIQUE);
	g_signal_connect(app, "activate", G_CALLBACK(create_window), NULL);

	// --version -v
	g_application_add_main_option(G_APPLICATION(app), "version", 'v', G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_NONE,
		_app("Show version number."), NULL);

	// --list -l
	g_application_add_main_option(G_APPLICATION(app), "list", 'l', G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_NONE,
		_app("List available themes."), NULL);

	// --theme <theme> -t <theme>
	g_application_add_main_option(G_APPLICATION(app), "theme", 't', G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_STRING,
		_app("Run with the specified theme."), "<theme>");

	// --screenshot <filename> -s <filename>
	gchar *text = g_strdup_printf(_app("Run and save a screenshot on %s (PNG)."), "SIGHUP");
	g_application_add_main_option(G_APPLICATION(app), "screenshot", 's', G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_STRING,
		text, "<filename>");
	g_free(text);

	// --ltr
	g_application_add_main_option(G_APPLICATION(app), "ltr", 0, G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_NONE,
		_app("Run with text from left to right (Left-To-Right)."), NULL);

	// --rtl
	g_application_add_main_option(G_APPLICATION(app), "rtl", 0, G_OPTION_FLAG_IN_MAIN, G_OPTION_ARG_NONE,
		_app("Run with text from right to left (Right-To-Left)."), NULL);

	g_application_register(G_APPLICATION(app), NULL, NULL);

	if (gtkThemeFaked) {
		// libadwaita is initialized, back to gtk-theme-name
		g_unsetenv("GTK_THEME");
		g_object_notify(G_OBJECT(gtk_settings_get_default()), "gtk-theme-name");
	}

	status = g_application_run(G_APPLICATION(app), argc, argv);
	g_object_unref(app);

	return status;
}

static void quit() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m quit()\n");

	g_list_free(list_system_theme);
	g_list_free(list_user_theme);
	list_system_theme = NULL;
	list_user_theme   = NULL;

	g_hash_table_destroy(hash_system_theme);
	g_hash_table_destroy(hash_user_theme);
	hash_system_theme = NULL;
	hash_user_theme   = NULL;

	accels_save();
	g_application_quit(g_application_get_default());
}

static gchar* get_versions() {

	gchar *cVersion, *compiled, *started, *result;
	#ifdef __STDC_VERSION__
		if      (__STDC_VERSION__ >= 202311L) cVersion = "C23";
		else if (__STDC_VERSION__ >= 201710L) cVersion = "C17";
		else if (__STDC_VERSION__ >= 201112L) cVersion = "C11";
		else if (__STDC_VERSION__ >= 199901L) cVersion = "C99";
		else if (__STDC_VERSION__ >= 199409L) cVersion = "C95";
		else                                  cVersion = "C??";
	#else
		cVersion = "C89/C90";
	#endif

	compiled = g_strdup_printf(_app("compiled in %s with: gtk %d.%d.%d, adwaita %d.%d.%d, glib %d.%d.%d, pango %s"),
		cVersion,
		GTK_MAJOR_VERSION, GTK_MINOR_VERSION, GTK_MICRO_VERSION,
		ADW_MAJOR_VERSION, ADW_MINOR_VERSION, ADW_MICRO_VERSION,
		GLIB_MAJOR_VERSION, GLIB_MINOR_VERSION, GLIB_MICRO_VERSION,
		PANGO_VERSION_STRING);
	started = g_strdup_printf(_app(" started with: gtk %d.%d.%d, adwaita %d.%d.%d, glib %d.%d.%d, pango %s"),
		gtk_get_major_version(), gtk_get_minor_version(), gtk_get_micro_version(),
		adw_get_major_version(), adw_get_minor_version(), adw_get_micro_version(),
		glib_major_version, glib_minor_version, glib_micro_version,
		pango_version_string());

	result = g_strdup_printf("%s\n%s", compiled, started);
	g_free(compiled);
	g_free(started);

	return result;
}

static void awf_load_themes(GHashTable* hashtable, gchar *directory) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m awf_load_themes(%s)\n", directory);

	if (g_file_test(directory, G_FILE_TEST_IS_DIR)) {

		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m themes_dir: %s\n", directory);

		GDir *dir = g_dir_open(directory, 0, NULL);
		if (dir) {
			const gchar *theme;
			while ((theme = g_dir_read_name(dir)) != NULL) {
				gchar *file = g_build_filename(directory, theme, GTK_DIRNAME, "gtk.css", NULL);
				if (g_file_test(file, G_FILE_TEST_IS_REGULAR))
					g_hash_table_replace(hashtable, g_strdup(theme), g_strdup(theme));
				g_free(file);
			}
			g_dir_close(dir);
		}
	}
}

static inline int awf_sort(gconstpointer a, gconstpointer b) {
	return g_ascii_strcasecmp((gchar*) a, (gchar*) b); //g_strcmp0((gchar*) a, (gchar*) b);
}

static void notify_updated_gtktheme(GSettings *settings, gchar *key) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m notify_updated_gtktheme(%s)\n", key);

	if (g_strcmp0("gtk-theme", key) == 0) {

		gchar *newTheme = g_settings_get_string(settings, key);
		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m SIGNAL_theme_update: %s\n", newTheme);

		find_and_check_menuradio(gtk_application_get_menubar(GTK_APPLICATION(g_application_get_default())), newTheme);
		g_free(newTheme);
	}
	else if (headbarIconLeft && headbarIconRight) {

		gboolean iconLeft = FALSE, iconRight = FALSE; // minimize, maximize, close, icon, menu
		gchar *tokens = g_settings_get_string(settings, key);

		if (tokens) {
			if (g_str_has_prefix(tokens, "icon") || g_str_has_prefix(tokens, "menu"))
				iconLeft = TRUE;
			else if (g_str_has_suffix(tokens, "icon") || g_str_has_suffix(tokens, "menu"))
				iconRight = TRUE;
			if (awf_debug)
				g_printf("\033[33m[debug]\033[00m headerbar_tokens: %s left:%d right:%d\n", tokens, iconLeft, iconRight);
			g_free(tokens);
		}

		gtk_widget_set_visible(headbarIconLeft, iconLeft);
		gtk_widget_set_visible(headbarIconRight, iconRight);
	}
}

static void update_text_direction(int direction) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_text_direction()\n");

	if ((direction == 1) && (gtk_widget_get_direction(window) != GTK_TEXT_DIR_LTR)) {

		gboolean toggle = gtk_notebook_get_scrollable(GTK_NOTEBOOK(notebook1));

		current_direction = 1;
		gtk_widget_set_default_direction(current_direction);

		gtk_scale_clear_marks(GTK_SCALE(scale5));
		update_marks(GTK_SCALE(scale5), toggle, GTK_POS_LEFT);

		gtk_scale_clear_marks(GTK_SCALE(scale6));
		update_marks(GTK_SCALE(scale6), toggle, GTK_POS_RIGHT);
	}
	else if ((direction == 2) && (gtk_widget_get_direction(window) != GTK_TEXT_DIR_RTL)) {

		gboolean toggle = gtk_notebook_get_scrollable(GTK_NOTEBOOK(notebook1));

		gtk_scale_clear_marks(GTK_SCALE(scale5));
		update_marks(GTK_SCALE(scale5), toggle, GTK_POS_RIGHT);

		gtk_scale_clear_marks(GTK_SCALE(scale6));
		update_marks(GTK_SCALE(scale6), toggle, GTK_POS_LEFT);

		current_direction = 2;
		gtk_widget_set_default_direction(current_direction);
	}

	// reset treeview scroll
	if (treescroll) {
		gtk_adjustment_set_value(gtk_scrolled_window_get_hadjustment(GTK_SCROLLED_WINDOW(treescroll)), (current_direction == 2) ? 2345 : 0);
		gtk_adjustment_set_value(gtk_scrolled_window_get_vadjustment(GTK_SCROLLED_WINDOW(treescroll)), 0);
	}
}

static void update_theme(gchar *newTheme) {

	if (!newTheme)
		return;

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_theme(%s)\n", newTheme);
	if (awf_debug)
		g_printf("\033[33m[debug]\033[00m update_theme_before: %s » %s\n", current_theme, newTheme);

	if (strcmp(newTheme, "refresh") == 0) {

		g_object_set(gtk_settings_get_default(), "gtk-theme-name", "Default", NULL);
		g_usleep(G_USEC_PER_SEC / 2);
		g_object_set(gtk_settings_get_default(), "gtk-theme-name", current_theme, NULL);
		g_object_notify(G_OBJECT(gtk_settings_get_default()), "gtk-theme-name");

		apply_natural_size();

		if (opt_screenshot) {
			g_timeout_add(250, take_screenshot, GINT_TO_POINTER(TRUE)); // wait for the window to be redrawn
		}
		else {
			gchar *text = g_strdup_printf(_app("Theme %s reloaded."), current_theme);
			update_statusbar(text);
			g_free(text);
		}

		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m update_theme_after1: %s\n", current_theme);
	}
	else if (strcmp(newTheme, "auto") == 0) {

		if (g_getenv("GTK_THEME")) {
			g_free(current_theme);
			current_theme = g_strdup(g_getenv("GTK_THEME"));
			apply_natural_size();
			g_unsetenv("GTK_THEME");
		}
		else {
			g_free(current_theme);
			g_object_get(gtk_settings_get_default(), "gtk-theme-name", &current_theme, NULL);
			apply_natural_size();
		}

		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m update_theme_after2: %s\n", current_theme);
	}
	else if (strcmp(newTheme, current_theme) != 0) {

		g_free(current_theme);
		#if GTK_CHECK_VERSION (4,20,0)
			g_object_notify(G_OBJECT(gtk_settings_get_default()), "gtk-interface-color-scheme");
		#endif
		g_object_set(gtk_settings_get_default(), "gtk-theme-name", newTheme, NULL); // @todo? useless for notify_updated_gtktheme
		g_object_get(gtk_settings_get_default(), "gtk-theme-name", &current_theme, NULL);
		g_object_notify(G_OBJECT(gtk_settings_get_default()), "gtk-theme-name");

		while (g_main_context_pending(NULL))
			g_main_context_iteration(NULL, FALSE);
		apply_natural_size();

		gchar *text = g_strdup_printf(_app("Theme %s loaded."), current_theme);
		update_statusbar(text);
		g_free(text);

		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m update_theme_after3: %s\n", current_theme);
	}
}

static void update_color_button(GtkWidget *button) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_color_button()*\n");

	GdkRGBA color;
	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
	if (!gtk_style_context_lookup_color(gtk_widget_get_style_context(button), "theme_selected_bg_color", &color))
		gdk_rgba_parse(&color, "#" AWF_COLOR);
	G_GNUC_END_IGNORE_DEPRECATIONS
	g_object_set(button, "rgba", &color, NULL);
}

static void update_statusbar(gchar *message) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_statusbar(%s)\n", message);

	if (window && statusbar) {

		GDateTime *now = g_date_time_new_now_local();
		gchar *buffer  = g_date_time_format(now, "%H:%M:%S");
		g_date_time_unref(now);

		gchar *text = g_strdup_printf("%s - %s", buffer, message);
		G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
		guint ctid = gtk_statusbar_get_context_id(GTK_STATUSBAR(statusbar), "gné");
		gtk_statusbar_remove_all(GTK_STATUSBAR(statusbar), ctid);
		gtk_statusbar_push(GTK_STATUSBAR(statusbar), ctid, text);
		G_GNUC_END_IGNORE_DEPRECATIONS
		g_free(text);
		g_free(buffer);

		gtk_widget_remove_css_class(statusbar, "flash");
		gtk_widget_queue_draw(statusbar);
		while (g_main_context_pending(NULL))
			g_main_context_iteration(NULL, FALSE);
		gtk_widget_add_css_class(statusbar, "flash");
	}
}

static void update_values(GtkRange *range) {

	if (allow_update_values) {

		allow_update_values = FALSE;
		double value = gtk_range_get_value(range);
		//if (awf_trace)
		//	g_printf("\033[36m[trace]\033[00m update_values(%f)*\n", value);

		// range(0..1)
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress1), value / 100.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress2), value / 100.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress3), value / 100.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress4), value / 100.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress8), value / 100.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress9), value / 100.0);

		// range(0..1)
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar1), value / 100.0);
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar2), value / 100.0);
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar5), value / 100.0);
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar6), value / 100.0);
		// range(0..5)
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar3), value / 100.0 * gtk_level_bar_get_max_value(GTK_LEVEL_BAR(levelbar3)));
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar4), value / 100.0 * gtk_level_bar_get_max_value(GTK_LEVEL_BAR(levelbar4)));
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar7), value / 100.0 * gtk_level_bar_get_max_value(GTK_LEVEL_BAR(levelbar7)));
		gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar8), value / 100.0 * gtk_level_bar_get_max_value(GTK_LEVEL_BAR(levelbar8)));

		// range(0..1)
		gtk_scale_button_set_value(GTK_SCALE_BUTTON(button15), value / 100.0);

		// range(0..100)
		if (scale1 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale1), value);
		if (scale2 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale2), value);
		if (scale3 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale3), value);
		if (scale4 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale4), value);
		if (scale5 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale5), value);
		if (scale6 != (GtkWidget*) range) gtk_range_set_value(GTK_RANGE(scale6), value);

		// text
		gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress8), value > 50);
		gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress9), value > 50);

		allow_update_values = TRUE;
	}
}

static void update_widgets() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_widgets()\n");

	// function called when the user clicks on [+] or [-] toolbar buttons
	// the button state is already changed, toggle = true when the [+] toolbar button is checked
	gboolean toggle = gtk_notebook_get_scrollable(GTK_NOTEBOOK(notebook1));

	// show progressbar and entry in toolbar and progressbar in statusbar when [+] toolbar button is NOT checked
	if (toggle) {
		gtk_widget_set_visible(progress8, FALSE);
		gtk_widget_set_visible(progress9, FALSE);
		gtk_widget_set_visible(toolbarentry, FALSE);
	}
	else {
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress8), 0.0);
		gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress9), 0.0);
		gtk_widget_set_visible(progress8, TRUE);
		gtk_widget_set_visible(progress9, TRUE);
		gtk_widget_set_visible(toolbarentry, TRUE);
	}

	// enabled or not
	gtk_widget_set_sensitive(scale2, toggle);
	gtk_widget_set_sensitive(scale4, toggle);
	gtk_widget_set_sensitive(scale6, toggle);
	gtk_widget_set_sensitive(progress2, toggle);
	gtk_widget_set_sensitive(progress4, toggle);
	gtk_widget_set_sensitive(levelbar2, toggle);
	gtk_widget_set_sensitive(levelbar4, toggle);
	gtk_widget_set_sensitive(levelbar6, toggle);
	gtk_widget_set_sensitive(levelbar8, toggle);

	// text or not
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress1), !toggle);
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress2), !toggle);
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress3), !toggle);
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress4), !toggle);
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress8), FALSE);
	gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progress9), FALSE);

	// marks
	gtk_scale_clear_marks(GTK_SCALE(scale5));
	update_marks(GTK_SCALE(scale5), !toggle, (current_direction == 2) ? GTK_POS_RIGHT : GTK_POS_LEFT);

	gtk_scale_clear_marks(GTK_SCALE(scale6));
	update_marks(GTK_SCALE(scale6), !toggle, (current_direction == 2) ? GTK_POS_LEFT : GTK_POS_RIGHT);

	// scrollable or not
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook1), !toggle);
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook2), !toggle);
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook3), !toggle);
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook4), !toggle);

	apply_natural_size();
}

static void update_marks(GtkScale *scale, gboolean value, int position) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m update_marks(%d)\n", position);

	if (value) {
		gtk_scale_add_mark(scale,   0, position, NULL);
		gtk_scale_add_mark(scale,  25, position, "25");
		gtk_scale_add_mark(scale,  50, position, "50");
		gtk_scale_add_mark(scale,  75, position, "75");
		gtk_scale_add_mark(scale, 100, position, NULL);
	}
	else {
		gtk_scale_add_mark(scale,   0, position, NULL);
		gtk_scale_add_mark(scale,  25, position, NULL);
		gtk_scale_add_mark(scale,  50, position, NULL);
		gtk_scale_add_mark(scale,  75, position, NULL);
		gtk_scale_add_mark(scale, 100, position, NULL);
	}
}

static void clear_entry(GtkEntry *entry) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m clear_entry()\n");

	gtk_editable_set_text(GTK_EDITABLE(entry), "");
}

static void apply_natural_size() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m apply_natural_size()\n");

	if (!awf_brkps) {
		gtk_window_set_default_size(GTK_WINDOW(window), 50, 50);
	}
	else if (scroll) {
		int width, height, min, nat;
		gtk_widget_measure(gtk_scrolled_window_get_child(GTK_SCROLLED_WINDOW(scroll)), GTK_ORIENTATION_HORIZONTAL, -1, &min, &nat, NULL, NULL);
		gtk_widget_measure(window, GTK_ORIENTATION_HORIZONTAL, -1, NULL, &width, NULL, NULL);
		width -= nat - min; // minimum width, same as without breakpoints
		gtk_widget_measure(window, GTK_ORIENTATION_VERTICAL, width, NULL, &height, NULL, NULL);
		gtk_window_set_default_size(GTK_WINDOW(window), width, height);
	}
}

static void display_notification() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m display_notification()\n");

	#if defined (WITH_LIBNOTIFY)
		if (notify_init(GETTEXT_PACKAGE)) {
			// Ubuntu 11.04 with libnotify-dev 0.5.x, so you must use libnotify-dev 0.7.x from Ubuntu 11.10
			NotifyNotification *notif = notify_notification_new(GETTEXT_PACKAGE, _app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."), "dialog-information");
			notify_notification_add_action(notif, "nothing", _gtk("Close"), NOTIFY_ACTION_CALLBACK(notify_uninit), NULL, NULL);
			notify_notification_add_action(notif, "close", _gtk("Close"), NOTIFY_ACTION_CALLBACK(notify_uninit), NULL, NULL);
			notify_notification_set_timeout(notif, 50000);
			notify_notification_show(notif, NULL);
			g_object_unref(G_OBJECT(notif));
			notify_uninit();
		}
	#endif
}

static void find_and_update_labels(GtkWidget *widget) { // whynot

	if (GTK_IS_LABEL(widget)) {
		gtk_label_set_ellipsize(GTK_LABEL(widget), PANGO_ELLIPSIZE_END);
	}
	else if (GTK_IS_WIDGET(widget)) {
		GtkWidget *child = gtk_widget_get_first_child(widget);
		while (child) {
			find_and_update_labels(child);
			child = gtk_widget_get_next_sibling(child);
		}
	}
}

static gboolean find_and_check_menuradio(GMenuModel *model, gchar *search) { // whynot

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m find_and_check_menuradio(%s)\n", search);

	int n = g_menu_model_get_n_items(model);
	const gchar *value = NULL;
	GVariant *info;

	for (int idx = 0; idx < n; idx++) {

		GMenuModel *submenu = g_menu_model_get_item_link(model, idx, G_MENU_LINK_SECTION);
		if (!submenu)
			submenu = g_menu_model_get_item_link(model, idx, G_MENU_LINK_SUBMENU);

		if (submenu) {
			// process submenu
			gboolean found = find_and_check_menuradio(submenu, search);
			g_object_unref(submenu);
			if (found)
				return TRUE;
		}
		else {
			// app.set-theme::theme_name(.[action]::[target])
			// check menuitem by label/target
			info = g_menu_model_get_item_attribute_value(model, idx, "target", NULL); // target or label = theme_name
			if (info) {
				value = g_variant_get_string(info, NULL);
				g_variant_unref(info);
				if (value && (g_strcmp0(value, search) == 0)) {
					// menuitem found by label/target
					// check menuitem by action
					info = g_menu_model_get_item_attribute_value(model, idx, "action", NULL); // action = disabled or set-theme
					if (info) {
						value = g_variant_get_string(info, NULL);
						g_variant_unref(info);
						if (value && (g_strcmp0(value, "disabled") != 0)) {
							// menuitem found by label/target + action not disabled
							g_action_group_activate_action(G_ACTION_GROUP(g_application_get_default()), "set-theme", g_variant_new_string(search)); // set state checked and activate action
							return TRUE;
						}
					}
				}
			}
		}
	}

	return FALSE;
}

static gboolean on_sighup(void *data) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m on_sighup()\n");

	update_theme("refresh");

	return G_SOURCE_CONTINUE;
}

static gboolean take_screenshot(void *reloaded) { // without window borders

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m take_screenshot()\n");

	gboolean result = FALSE;
	gchar *path = opt_screenshot ? g_strdup(opt_screenshot) : g_build_filename(g_get_tmp_dir(), GETTEXT_PACKAGE ".png", NULL);
	graphene_rect_t bounds;
	GdkPaintable *paintable = gtk_widget_paintable_new(window);
	int width = gdk_paintable_get_intrinsic_width(paintable), height = gdk_paintable_get_intrinsic_height(paintable), top = 0;

	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
	GtkBorder padding = { 0 };
	GtkStyleContext *context = gtk_widget_get_style_context(GTK_WIDGET(window));
	G_GNUC_END_IGNORE_DEPRECATIONS

	// remove headerbar and extra spaces for screenshot
	GtkWidget *child = adw_application_window_get_content(ADW_APPLICATION_WINDOW(window));
	if (gtk_widget_compute_bounds(child, window, &bounds)) {
		width  = (int) (bounds.origin.x * 2 + bounds.size.width); // * 2 for negative margin
		height = (int) (bounds.origin.y + bounds.size.height);
	}

	// find the window padding
	gtk_style_context_get_padding(context, &padding);

	// action
	GtkSnapshot *snapshot = gtk_snapshot_new();
	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
	gtk_snapshot_render_background(snapshot, context,
		-padding.left, -padding.top,
		width + padding.left + padding.right, height + padding.top + padding.bottom);
	G_GNUC_END_IGNORE_DEPRECATIONS

	GTK_WIDGET_GET_CLASS(GTK_WIDGET(window))->snapshot(GTK_WIDGET(window), snapshot);
	GskRenderNode *node = gtk_snapshot_free_to_node(snapshot);

	if (node) {
		// remove headerbar from screenshot
		if (gtk_widget_get_visible(headerbar) && gtk_widget_compute_bounds(headerbar, window, &bounds))
			top = (int) (bounds.origin.y + bounds.size.height);

		GskRenderer *renderer = gtk_native_get_renderer(GTK_NATIVE(window));
		bounds = GRAPHENE_RECT_INIT(0, (float) top, (float) width, (float) (height - top));
		GdkTexture *texture = gsk_renderer_render_texture(renderer, node, &bounds);
		result = gdk_texture_save_to_png(texture, path);

		if (!result)
			g_printf("\033[1;31m[error]\033[00m screenshot error: save width=%d height=%d\n", width, height - top);

		g_object_unref(texture);
		gsk_render_node_unref(node);
	}
	else {
		g_printf("\033[1;31m[error]\033[00m screenshot error: node width=%d height=%d node=%p\n", width, height, node);
	}

	g_object_unref(paintable);

	gchar *text;
	if (reloaded)
		text = result ? g_strdup_printf(_app("Theme %s reloaded, then screenshot saved (%s)."), current_theme, path) :
			g_strdup_printf(_app("Theme %s reloaded (error saving screenshot)."), current_theme);
	else
		text = result ? g_strdup_printf(_app("Screenshot saved (%s)."), path) : g_strdup(_app("Error saving screenshot."));

	update_statusbar(text);
	g_free(text);
	g_free(path);

	return FALSE;
}


// layout and widgets

static void create_window(GtkApplication *app) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_window()\n");

	if (window) {
		gtk_window_present(GTK_WINDOW(window));
		return;
	}

	GPtrArray *breakpoints = NULL;
	GtkWidget *vboxWindow, *widgets;
	gboolean iconLeft = FALSE, iconRight = FALSE;
	gchar *text;

	// window
	window = adw_application_window_new(app);
	gtk_widget_set_name(GTK_WIDGET(window), "AwfMainWindow");
	gtk_window_set_icon_name(GTK_WINDOW(window), GETTEXT_PACKAGE);

	text = g_strdup_printf(_app("A widget factory - GTK %d.%d Adwaita %d.%d"), GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
	gtk_window_set_title(GTK_WINDOW(window), text);
	g_free(text);

	// theme auto or from command line
	update_theme(opt_theme);

	if (current_direction == 0)
		current_direction = (gtk_widget_get_default_direction() == GTK_TEXT_DIR_LTR) ? 1 : 2;

	// layout
	vboxWindow = adw_toolbar_view_new();
	adw_application_window_set_content(ADW_APPLICATION_WINDOW(window), vboxWindow);

		// menubar
		GMenu *gmm = g_menu_new();
		create_traditional_menubar(app, gmm);
		gtk_application_set_menubar(app, G_MENU_MODEL(gmm));
		gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW(window), FALSE);

		// headerbar
		const gchar *config = g_getenv("GTK_CSD");
		if (config && (strcmp(config, "1") == 0)) {

			// enable CSD for dialogs
			g_object_set(gtk_settings_get_default(), "gtk-dialogs-use-header", TRUE, NULL);

			GtkWidget *button;
			headerbar = adw_header_bar_new();

			gchar *tokens; // minimize, maximize, close, icon, menu
			g_object_get(gtk_widget_get_settings(headerbar), "gtk-decoration-layout", &tokens, NULL);
			if (g_str_has_prefix(tokens, "icon") || g_str_has_prefix(tokens, "menu"))
				iconLeft = TRUE;
			else if (g_str_has_suffix(tokens, "icon") || g_str_has_suffix(tokens, "menu"))
				iconRight = TRUE;
			if (awf_debug)
				g_printf("\033[33m[debug]\033[00m headerbar_tokens: %s left:%d right:%d\n", tokens, iconLeft, iconRight);
			g_free(tokens);

			// left
			headbarIconLeft = gtk_image_new_from_icon_name(GETTEXT_PACKAGE);
			gtk_widget_add_css_class(headbarIconLeft, "app-icon");
			gtk_widget_set_visible(headbarIconLeft, iconLeft);
			adw_header_bar_pack_start(ADW_HEADER_BAR(headerbar), headbarIconLeft);

			button = gtk_menu_button_new();
			gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(button), G_MENU_MODEL(gmm));
			gtk_menu_button_set_icon_name(GTK_MENU_BUTTON(button), "open-menu-symbolic");
			adw_header_bar_pack_start(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn1");
			adw_header_bar_pack_start(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn2");
			gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(button), TRUE);
			adw_header_bar_pack_start(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn3");
			adw_header_bar_pack_start(ADW_HEADER_BAR(headerbar), button);

			// right
			headbarIconRight = gtk_image_new_from_icon_name(GETTEXT_PACKAGE);
			gtk_widget_add_css_class(headbarIconRight, "app-icon");
			gtk_widget_set_visible(headbarIconRight, iconRight);
			adw_header_bar_pack_end(ADW_HEADER_BAR(headerbar), headbarIconRight);

			button = gtk_menu_button_new();
			gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(button), G_MENU_MODEL(gmm));
			gtk_menu_button_set_icon_name(GTK_MENU_BUTTON(button), "open-menu-symbolic");
			adw_header_bar_pack_end(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn6");
			adw_header_bar_pack_end(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn5");
			gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(button), TRUE);
			adw_header_bar_pack_end(ADW_HEADER_BAR(headerbar), button);

			button = gtk_toggle_button_new_with_label("Btn4");
			adw_header_bar_pack_end(ADW_HEADER_BAR(headerbar), button);

			adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(vboxWindow), headerbar);
		}
		else {
			headerbar = adw_header_bar_new();
			adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(vboxWindow), headerbar);
		}

		menubar = gtk_popover_menu_bar_new_from_model(G_MENU_MODEL(gmm));
		if (awf_brkps) {
			menuwrap = g_menu_new();

			// prepare a compact copy of the menu (only Menu)
			// but without any visual changes
			//g_menu_append_submenu(menuwrap, _app("_Menu"), G_MENU_MODEL(gmm));

			// prepare a compact copy of the menu (Options + Interface + Help)
			// but without any visual changes
			GMenu *sub = g_menu_new();
			int idx, n = g_menu_model_get_n_items(G_MENU_MODEL(gmm));
			for (idx = 0; idx < n; idx++) {
				GMenuItem *menuitem = g_menu_item_new_from_model(G_MENU_MODEL(gmm), idx);
				g_menu_append_item(((idx == 0) || (idx == n - 1)) ? menuwrap : sub, menuitem);
				g_object_unref(menuitem);
			}
			g_menu_insert_submenu(menuwrap, 1, _app("_Interface"), G_MENU_MODEL(sub));
			g_object_unref(sub);
		}

		adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(vboxWindow), menubar);
		g_object_unref(gmm);

		// toolbar
		toolbar = BOXH;
		gtk_widget_add_css_class(toolbar, "primary-toolbar");
		if (awf_brkps) {

			GtkWidget *toolscroll = gtk_scrolled_window_new();
			gtk_widget_add_css_class(toolscroll, "scrolled-toolbar");
			gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(toolscroll), GTK_POLICY_EXTERNAL, GTK_POLICY_NEVER);
			gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(toolscroll), toolbar);

			adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(vboxWindow), toolscroll);
			create_toolbar(toolbar);

			// convert vertical scroll to horizontal scroll
			GtkEventController *event = gtk_event_controller_scroll_new(GTK_EVENT_CONTROLLER_SCROLL_VERTICAL);
			gtk_event_controller_set_propagation_phase(event, GTK_PHASE_CAPTURE);
			g_signal_connect(event, "scroll", G_CALLBACK(on_scrolltoolbar), toolscroll);
			gtk_widget_add_controller(toolscroll, event);
		}
		else {
			//add_to(vboxWindow, toolbar, FALSE, FALSE, 0, 0);
			adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(vboxWindow), toolbar);
			create_toolbar(toolbar);
		}

		// widgets
		widgets = BOXV;
		if (awf_brkps) {
			scroll = gtk_scrolled_window_new();
			adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(vboxWindow), scroll);
			gtk_scrolled_window_set_propagate_natural_width(GTK_SCROLLED_WINDOW(scroll), TRUE);
			gtk_scrolled_window_set_propagate_natural_height(GTK_SCROLLED_WINDOW(scroll), TRUE);
			gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), widgets);
			breakpoints = create_widgets(widgets);
		}
		else {
			//add_to(vboxWindow, widgets, TRUE, TRUE, 0, 0);
			adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(vboxWindow), widgets);
			create_widgets(widgets);
		}

		// statusbar
		G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
		statusbar = gtk_statusbar_new();
		gtk_widget_set_halign(gtk_widget_get_first_child(statusbar), GTK_ALIGN_FILL); // statusbar > box
		gtk_widget_set_hexpand(gtk_widget_get_first_child(statusbar), TRUE);          // statusbar > box
		gtk_widget_set_hexpand(gtk_widget_get_first_child(gtk_widget_get_first_child(statusbar)), TRUE); // statusbar > box > label
		adw_toolbar_view_add_bottom_bar(ADW_TOOLBAR_VIEW(vboxWindow), statusbar);

			progress9 = gtk_progress_bar_new();
			gtk_widget_set_size_request(progress9, 140, 1);
			gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress9), 0);
			gtk_orientable_set_orientation(GTK_ORIENTABLE(progress9), GTK_ORIENTATION_HORIZONTAL);
			gtk_widget_set_visible(progress9, FALSE);
			gtk_widget_set_valign(progress9, GTK_ALIGN_CENTER);
			gtk_widget_set_halign(progress9, GTK_ALIGN_END);
			gtk_widget_set_hexpand(progress9, TRUE);
			gtk_widget_insert_after(progress9, gtk_widget_get_first_child(statusbar), gtk_widget_get_first_child(gtk_widget_get_first_child(statusbar))); // statusbar > box > label, statusbar > box > progressbar

			GtkCssProvider *provider = gtk_css_provider_new();
			gtk_css_provider_load_from_data(provider,
				"@keyframes statusbarflash {"
				"  0%   { background-color: @theme_selected_bg_color; }"
				"  100% { background-color: transparent; }"
				"}"
				"#AwfMainWindow statusbar.flash {"
				"  animation: statusbarflash 1s ease-out forwards;"
				"}"
			, -1);
			gtk_style_context_add_provider_for_display(gdk_display_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_FALLBACK);
			g_object_unref(provider);
			G_GNUC_END_IGNORE_DEPRECATIONS

		text = g_strdup_printf(_app("Theme %s loaded."), current_theme);
		update_statusbar(text);
		g_free(text);

	// go go go
	update_text_direction(current_direction);
	g_signal_connect(window, "destroy", G_CALLBACK(quit), NULL);

	#if defined (G_OS_UNIX)
		g_unix_signal_add(SIGHUP, on_sighup, NULL);
	#endif

	#if defined (G_OS_UNIX)
		GSettingsSchema *schema;
		GSettingsSchemaSource *source = g_settings_schema_source_get_default();
		gchar *value;

		if (source) {
			if ((schema = g_settings_schema_source_lookup(source, value = "org.gnome.desktop.interface", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::gtk-theme", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}
			if ((schema = g_settings_schema_source_lookup(source, value = "org.mate.interface", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::gtk-theme", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}

			if ((schema = g_settings_schema_source_lookup(source, value = "org.gnome.desktop.wm.preferences", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::button-layout", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}
			if ((schema = g_settings_schema_source_lookup(source, value = "org.cinnamon.desktop.wm.preferences", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::button-layout", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}
			if ((schema = g_settings_schema_source_lookup(source, value = "org.mate.Marco.general", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::button-layout", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}
			if ((schema = g_settings_schema_source_lookup(source, value = "org.mate.interface", FALSE))) {
				g_signal_connect(g_settings_new(value), "changed::gtk-decoration-layout", G_CALLBACK(notify_updated_gtktheme), NULL);
				g_settings_schema_unref(schema);
			}
		}
	#endif

	// gtk-can-change-accels for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	accels_load(app);

	// keypad 0-9 does not trigger 0-9 shortcuts, so it is done manually
	GtkEventController *event = gtk_event_controller_key_new();
	gtk_event_controller_set_propagation_phase(event, GTK_PHASE_CAPTURE);
	g_signal_connect(event, "key-pressed", G_CALLBACK(accels_keypad), NULL);
	gtk_widget_add_controller(window, event);
	g_signal_connect(gtk_window_get_toplevels(), "items-changed", G_CALLBACK(accels_dialog), app);
	#if ADW_CHECK_VERSION (1,5,0)
		g_signal_connect(adw_application_window_get_dialogs(ADW_APPLICATION_WINDOW(window)), "items-changed", G_CALLBACK(accels_dialog), app);
	#endif

	gtk_widget_grab_focus(gtk_widget_get_first_child(toolbar)); // focus on the first toolbar button
	gtk_window_present(GTK_WINDOW(window));
	accels_attach(menubar); // enable accels change
	g_signal_connect_swapped(menubar, "notify::menu-model", G_CALLBACK(accels_attach), menubar); // enable again accels change after a breakpoint

	#if ADW_CHECK_VERSION (1,4,0)
	if (awf_brkps && breakpoints) {
		// not yet applied
		apply_natural_size();
		// enable breakpoints, AFTER the window creation, so after the window takes its natural size
		for (guint idx = 0; idx < breakpoints->len; idx++)
			adw_application_window_add_breakpoint(ADW_APPLICATION_WINDOW(window), g_ptr_array_index(breakpoints, idx));
		g_ptr_array_free(breakpoints, TRUE);
	}
	#endif
}

static GPtrArray* create_widgets(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_widgets()\n");

	GtkWidget *pairA = BOXH, *pairB = BOXH, *sep1 = SEPV, *sep2 = SEPV, *sep3 = SEPV, *sep4 = SEPH;
	GtkWidget *hboxColumns = BOXH;
	GtkWidget *vboxColumn1 = BOXV, *vboxComboEntry = BOXV, *hboxSpin = BOXH, *hboxCheckRadio = BOXH, *vboxCheck = BOXV, *vboxRadio = BOXV;
	GtkWidget *vboxColumn2 = BOXV, *vboxButtons = BOXV, *hboxBtns1 = BOXH, *hboxBtns2 = BOXH, *hboxBtns3 = BOXH, *hboxBtns4 = BOXH;
	GtkWidget *vboxColumn3 = BOXV, *vboxProgress1 = BOXV, *vboxProgress2 = BOXV, *hboxProgress1 = BOXH, *hboxProgress2 = BOXH;
	GtkWidget *vboxColumn4 = BOXV, *vboxOthers = BOXV, *hboxLabel = BOXH, *hboxSpinner = BOXH;
	GtkWidget *vpane = PANEV, *hpane1 = PANEH, *hpane2 = PANEH;
	GtkWidget *hboxFrame1 = BOXH, *hboxFrame2 = BOXH, *hboxNotebook1 = BOXH, *hboxNotebook2 = BOXH;

	// columns layout
	add_to(root, hboxColumns, TRUE, TRUE, 0, 0);

		add_to(hboxColumns, pairA, TRUE, TRUE, 0, 0); // for breakpoints
		add_to(hboxColumns, sep4, FALSE, FALSE, 0, 0);
			gtk_widget_set_visible(sep4, FALSE);
		add_to(hboxColumns, pairB, TRUE, TRUE, 0, 0); // for breakpoints

		// column 1
		add_to(pairA, vboxColumn1, TRUE, TRUE, 5, 0);
			add_to(vboxColumn1, vboxComboEntry, FALSE, TRUE, 5, 3);
				create_entries(vboxComboEntry);
			add_to(vboxColumn1, hboxSpin, FALSE, FALSE, 5, 0);
				create_spinbuttons(hboxSpin);
			add_to(vboxColumn1, hboxCheckRadio, FALSE, TRUE, 5, 0);
				add_to(hboxCheckRadio, vboxCheck, TRUE, TRUE, 0, 0);
					create_checkbuttons(vboxCheck);
				add_to(hboxCheckRadio, vboxRadio, TRUE, TRUE, 0, 0);
					create_radiobuttons(vboxRadio);
		add_to(pairA, sep1, FALSE, FALSE, 0, 0);

		// column 2
		add_to(pairA, vboxColumn2, TRUE, TRUE, 5, 0);
			add_to(vboxColumn2, vboxButtons, FALSE, TRUE, 5, 3);
			add_to(vboxColumn2, hboxBtns1, FALSE, FALSE, 5, 3);
			add_to(vboxColumn2, hboxBtns2, FALSE, FALSE, 5, 3);
			add_to(vboxColumn2, hboxBtns3, FALSE, FALSE, 5, 3);
			add_to(vboxColumn2, hboxBtns4, FALSE, FALSE, 5, 3);
				create_otherbuttons(vboxButtons, hboxBtns1, hboxBtns2, hboxBtns3, hboxBtns4);
		add_to(pairA, sep2, FALSE, FALSE, 0, 0);

		// column 3
		add_to(pairB, vboxColumn3, TRUE, TRUE, 5, 0);
			add_to(vboxColumn3, vboxProgress1, FALSE, TRUE, 6, 10);
			add_to(vboxColumn3, hboxProgress1, FALSE, FALSE, 5, 10);
			add_to(vboxColumn3, hboxProgress2, FALSE, FALSE, 5, 10);
			add_to(vboxColumn3, vboxProgress2, FALSE, TRUE, 5, 10);
				create_progressbars(vboxProgress1, hboxProgress1, hboxProgress2, vboxProgress2);
		add_to(pairB, sep3, FALSE, FALSE, 0, 0);

		// column 4
		add_to(pairB, vboxColumn4, TRUE, TRUE, 5, 0);
			add_to(vboxColumn4, vboxOthers, FALSE, TRUE, 5, 3);
				create_treeview(vboxOthers);
				add_to(vboxOthers, hboxLabel, FALSE, TRUE, 5, 0);
					create_labels(hboxLabel);
				add_to(vboxOthers, hboxSpinner, FALSE, TRUE, 5, 0);
					create_spinners(hboxSpinner);
				create_expander(vboxOthers);

	add_to(root, SEPH, FALSE, FALSE, 0, 0);

	// paned layout
	add_to(root, vpane, TRUE, TRUE, 0, 0);

		gtk_paned_set_start_child(GTK_PANED(vpane), hpane1);
		gtk_paned_set_shrink_start_child(GTK_PANED(vpane), FALSE);
		gtk_widget_set_size_request(hpane1, -1, 70); // The 70

			gtk_box_set_homogeneous(GTK_BOX(hboxFrame1), TRUE);
			gtk_box_set_spacing(GTK_BOX(hboxFrame1), 3);
			gtk_widget_set_margin_start(hboxFrame1, 10);
			gtk_widget_set_margin_end(hboxFrame1, 10);
			gtk_widget_set_margin_top(hboxFrame1, 10);
			gtk_widget_set_margin_bottom(hboxFrame1, 10);
			gtk_paned_set_start_child(GTK_PANED(hpane1), hboxFrame1);
			gtk_paned_set_resize_start_child(GTK_PANED(hpane1), FALSE);
			gtk_paned_set_shrink_start_child(GTK_PANED(hpane1), FALSE);

			gtk_box_set_homogeneous(GTK_BOX(hboxFrame2), TRUE);
			gtk_box_set_spacing(GTK_BOX(hboxFrame2), 3);
			gtk_widget_set_margin_start(hboxFrame2, 10);
			gtk_widget_set_margin_end(hboxFrame2, 10);
			gtk_widget_set_margin_top(hboxFrame2, 10);
			gtk_widget_set_margin_bottom(hboxFrame2, 10);
			gtk_paned_set_end_child(GTK_PANED(hpane1), hboxFrame2);

			create_frames(hboxFrame1, hboxFrame2);

		gtk_paned_set_end_child(GTK_PANED(vpane), hpane2);
		gtk_paned_set_shrink_end_child(GTK_PANED(vpane), FALSE);
		//gtk_widget_set_size_request(hpane2, -1, 125); // The 125

			gtk_box_set_homogeneous(GTK_BOX(hboxNotebook1), TRUE);
			gtk_box_set_spacing(GTK_BOX(hboxNotebook1), 3);
			gtk_widget_set_margin_start(hboxNotebook1, 10);
			gtk_widget_set_margin_end(hboxNotebook1, 10);
			gtk_widget_set_margin_top(hboxNotebook1, 10);
			gtk_widget_set_margin_bottom(hboxNotebook1, 10);
			gtk_paned_set_start_child(GTK_PANED(hpane2), hboxNotebook1);
			gtk_paned_set_resize_start_child(GTK_PANED(hpane2), FALSE);
			gtk_paned_set_shrink_start_child(GTK_PANED(hpane2), FALSE);

			gtk_box_set_homogeneous(GTK_BOX(hboxNotebook2), TRUE);
			gtk_box_set_spacing(GTK_BOX(hboxNotebook2), 3);
			gtk_widget_set_margin_start(hboxNotebook2, 10);
			gtk_widget_set_margin_end(hboxNotebook2, 10);
			gtk_widget_set_margin_top(hboxNotebook2, 10);
			gtk_widget_set_margin_bottom(hboxNotebook2, 10);
			gtk_paned_set_end_child(GTK_PANED(hpane2), hboxNotebook2);

			create_notebooks(hboxNotebook1, hboxNotebook2);

	// layout breakpoints
	#if ADW_CHECK_VERSION (1,4,0)
	if (awf_brkps) {

		GPtrArray *breakpoints = g_ptr_array_new();
		int width, height, menu;
		gchar *cond;

		// DEFAULT / 4 columns + 2 lines
		gtk_widget_measure(root, GTK_ORIENTATION_HORIZONTAL, -1, &width, NULL, NULL, NULL);
		gtk_widget_measure(menubar, GTK_ORIENTATION_HORIZONTAL, -1, NULL, &menu, NULL, NULL);
		gtk_widget_measure(hpane2, GTK_ORIENTATION_VERTICAL, -1, NULL, &height, NULL, NULL);

		// BP1 / 2 columns + 1 column of 4 lines
		cond = g_strdup_printf("max-width: %dpx", width - 1);
		AdwBreakpoint *bp1 = adw_breakpoint_new(adw_breakpoint_condition_parse(cond));
		g_free(cond);

		adw_breakpoint_add_setters(bp1,
			G_OBJECT(hboxColumns), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(sep2), "visible", FALSE,
			G_OBJECT(sep4), "visible", TRUE,
			G_OBJECT(vpane), "position-set", FALSE,
			G_OBJECT(vpane), "height-request", height * 3,
			G_OBJECT(vpane), "resize-start-child", TRUE,
			G_OBJECT(vpane), "resize-end-child", TRUE,
			G_OBJECT(vpane), "shrink-start-child", FALSE,
			G_OBJECT(vpane), "shrink-end-child", FALSE,
			// line 1
			G_OBJECT(pairA), "hexpand", FALSE,
			G_OBJECT(pairA), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn1), "hexpand", FALSE,
			G_OBJECT(vboxColumn1), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn2), "hexpand", FALSE,
			G_OBJECT(vboxColumn2), "halign", GTK_ALIGN_CENTER,
			// line 2
			G_OBJECT(pairB), "hexpand", FALSE,
			G_OBJECT(pairB), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn3), "hexpand", FALSE,
			G_OBJECT(vboxColumn3), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn4), "hexpand", FALSE,
			G_OBJECT(vboxColumn4), "halign", GTK_ALIGN_CENTER,
			// line 3 - 4
			G_OBJECT(hpane1), "position-set", FALSE,
			G_OBJECT(hpane1), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane1), "resize-start-child", TRUE,
			G_OBJECT(hpane1), "resize-end-child", TRUE,
			G_OBJECT(hpane1), "shrink-start-child", FALSE,
			G_OBJECT(hpane1), "shrink-end-child", FALSE,
			// line 5 - 6
			G_OBJECT(hpane2), "position-set", FALSE,
			G_OBJECT(hpane2), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane2), "resize-start-child", TRUE,
			G_OBJECT(hpane2), "resize-end-child", TRUE,
			G_OBJECT(hpane2), "shrink-start-child", FALSE,
			G_OBJECT(hpane2), "shrink-end-child", FALSE,
			NULL);

		g_ptr_array_add(breakpoints, bp1);

		// BP2 / compact menu + 2 columns + 1 column of 4 lines
		cond = g_strdup_printf("max-width: %dpx", menu + 20);
		AdwBreakpoint *bp2 = adw_breakpoint_new(adw_breakpoint_condition_parse(cond));
		g_free(cond);

		adw_breakpoint_add_setters(bp2,
			G_OBJECT(menubar), "menu-model", menuwrap,
			G_OBJECT(hboxColumns), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(sep2), "visible", FALSE,
			G_OBJECT(sep4), "visible", TRUE,
			G_OBJECT(vpane), "position-set", FALSE,
			G_OBJECT(vpane), "height-request", height * 3,
			G_OBJECT(vpane), "resize-start-child", TRUE,
			G_OBJECT(vpane), "resize-end-child", TRUE,
			G_OBJECT(vpane), "shrink-start-child", FALSE,
			G_OBJECT(vpane), "shrink-end-child", FALSE,
			// line 1
			G_OBJECT(pairA), "hexpand", FALSE,
			G_OBJECT(pairA), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn1), "hexpand", FALSE,
			G_OBJECT(vboxColumn1), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn2), "hexpand", FALSE,
			G_OBJECT(vboxColumn2), "halign", GTK_ALIGN_CENTER,
			// line 2
			G_OBJECT(pairB), "hexpand", FALSE,
			G_OBJECT(pairB), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn3), "hexpand", FALSE,
			G_OBJECT(vboxColumn3), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn4), "hexpand", FALSE,
			G_OBJECT(vboxColumn4), "halign", GTK_ALIGN_CENTER,
			// line 3 - 4
			G_OBJECT(hpane1), "position-set", FALSE,
			G_OBJECT(hpane1), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane1), "resize-start-child", TRUE,
			G_OBJECT(hpane1), "resize-end-child", TRUE,
			G_OBJECT(hpane1), "shrink-start-child", FALSE,
			G_OBJECT(hpane1), "shrink-end-child", FALSE,
			// line 5 - 6
			G_OBJECT(hpane2), "position-set", FALSE,
			G_OBJECT(hpane2), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane2), "resize-start-child", TRUE,
			G_OBJECT(hpane2), "resize-end-child", TRUE,
			G_OBJECT(hpane2), "shrink-start-child", FALSE,
			G_OBJECT(hpane2), "shrink-end-child", FALSE,
			NULL);

		g_ptr_array_add(breakpoints, bp2);

		// BP3 / compact menu + 1 column
		cond = g_strdup_printf("max-width: %dpx", width / 2);
		AdwBreakpoint *bp3 = adw_breakpoint_new(adw_breakpoint_condition_parse(cond));
		g_free(cond);

		adw_breakpoint_add_setters(bp3,
			G_OBJECT(menubar), "menu-model", menuwrap,
			G_OBJECT(hboxColumns), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(sep1), "visible", TRUE,
			G_OBJECT(sep1), "orientation", GTK_ORIENTATION_HORIZONTAL,
			G_OBJECT(sep2), "visible", TRUE,
			G_OBJECT(sep2), "orientation", GTK_ORIENTATION_HORIZONTAL,
			G_OBJECT(sep3), "visible", TRUE,
			G_OBJECT(sep3), "orientation", GTK_ORIENTATION_HORIZONTAL,
			G_OBJECT(sep4), "visible", FALSE,
			G_OBJECT(vpane), "position-set", FALSE,
			G_OBJECT(vpane), "height-request", height * 5,
			G_OBJECT(vpane), "resize-start-child", TRUE,
			G_OBJECT(vpane), "resize-end-child", TRUE,
			G_OBJECT(vpane), "shrink-start-child", FALSE,
			G_OBJECT(vpane), "shrink-end-child", FALSE,
			// line 1 - 2
			G_OBJECT(pairA), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(pairA), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn1), "hexpand", FALSE,
			G_OBJECT(vboxColumn1), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn2), "hexpand", FALSE,
			G_OBJECT(vboxColumn2), "halign", GTK_ALIGN_CENTER,
			// line 3 - 4
			G_OBJECT(pairB), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(pairB), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn3), "hexpand", FALSE,
			G_OBJECT(vboxColumn3), "halign", GTK_ALIGN_CENTER,
			G_OBJECT(vboxColumn4), "hexpand", FALSE,
			G_OBJECT(vboxColumn4), "halign", GTK_ALIGN_CENTER,
			// line 5 - 6
			G_OBJECT(hpane1), "position-set", FALSE,
			G_OBJECT(hpane1), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane1), "resize-start-child", TRUE,
			G_OBJECT(hpane1), "resize-end-child", TRUE,
			G_OBJECT(hpane1), "shrink-start-child", FALSE,
			G_OBJECT(hpane1), "shrink-end-child", FALSE,
			G_OBJECT(hboxFrame1), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hboxFrame2), "orientation", GTK_ORIENTATION_VERTICAL,
			// line 7 - 8
			G_OBJECT(hpane2), "position-set", FALSE,
			G_OBJECT(hpane2), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hpane2), "resize-start-child", TRUE,
			G_OBJECT(hpane2), "resize-end-child", TRUE,
			G_OBJECT(hpane2), "shrink-start-child", FALSE,
			G_OBJECT(hpane2), "shrink-end-child", FALSE,
			G_OBJECT(hboxNotebook1), "orientation", GTK_ORIENTATION_VERTICAL,
			G_OBJECT(hboxNotebook2), "orientation", GTK_ORIENTATION_VERTICAL,
			NULL);

		g_ptr_array_add(breakpoints, bp3);

		return breakpoints;
	}
	#endif

	return NULL;
}

static void add_to(GtkWidget *root, GtkWidget *widget, gboolean expand, gboolean fill, guint padding, guint spacing) {

	if (expand && fill) {
		gtk_widget_set_halign(widget, GTK_ALIGN_FILL);
		gtk_widget_set_valign(widget, GTK_ALIGN_FILL);
		gtk_widget_set_hexpand(widget, TRUE);
		gtk_widget_set_vexpand(widget, TRUE);
	}
	else if (expand) {
		gtk_widget_set_halign(widget, GTK_ALIGN_FILL);
		gtk_widget_set_valign(widget, GTK_ALIGN_START);
		gtk_widget_set_hexpand(widget, FALSE);
		gtk_widget_set_vexpand(widget, FALSE);
	}
	else {
		gtk_widget_set_hexpand(widget, FALSE);
		gtk_widget_set_vexpand(widget, FALSE);
	}

	if (GTK_IS_BOX(widget) && (padding > 0)) {
		gtk_widget_set_margin_start(widget, padding);
		gtk_widget_set_margin_end(widget, padding);
		gtk_widget_set_margin_top(widget, padding);
		gtk_widget_set_margin_bottom(widget, padding);
	}

	if (GTK_IS_BOX(widget) && (spacing > 0)) {
		gtk_box_set_spacing(GTK_BOX(widget), spacing);
	}

	gtk_box_append(GTK_BOX(root), widget);

	if (!GTK_IS_BOX(widget)) {
		G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
		GtkStyleContext *style = gtk_widget_get_style_context(widget);
		gchar *nodes = gtk_style_context_to_string(style, GTK_STYLE_CONTEXT_PRINT_RECURSE);
		G_GNUC_END_IGNORE_DEPRECATIONS
		const char *title = gtk_widget_get_tooltip_text(widget);
		gchar *text = g_strconcat(title ? title : "", "\n", nodes, NULL);
		// @todo remove [ ]
		g_strstrip(text);
		gtk_widget_set_tooltip_text(widget, text);
		g_free(nodes);
		g_free(text);
	}
}

static void create_toolbar(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_toolbar()\n");

	GtkWidget *icon1, *icon2, *icon3, *icon4, *icon5, *icon6, *icon7, *icon8, *icon9;

	// GTK_BUTTON
	icon1 = gtk_button_new_from_icon_name("document-open");
	gtk_widget_add_css_class(icon1, "flat");
	g_signal_connect(icon1, "clicked", G_CALLBACK(dialog_open), NULL);

	icon2 = gtk_button_new_from_icon_name("document-open");
	gtk_widget_set_sensitive(icon2, FALSE);

	icon3 = gtk_button_new_from_icon_name("document-save");
	gtk_widget_add_css_class(icon3, "flat");
	g_signal_connect(icon3, "clicked", G_CALLBACK(dialog_save), NULL);

	icon4 = gtk_button_new_from_icon_name("view-refresh");
	g_signal_connect_swapped(icon4, "clicked", G_CALLBACK(on_sighup), NULL);

	icon5 = gtk_button_new_from_icon_name("camera-photo");
	g_signal_connect_swapped(icon5, "clicked", G_CALLBACK(take_screenshot), FALSE);

	icon6 = gtk_button_new_from_icon_name("dialog-information");
	g_signal_connect(icon6, "clicked", G_CALLBACK(display_notification), NULL);
	#if !defined (WITH_LIBNOTIFY)
		gtk_widget_set_sensitive(icon6, FALSE);
	#endif

	// GTK_TOGGLE_BUTTON
	icon7 = gtk_toggle_button_new();
	gtk_button_set_icon_name(GTK_BUTTON(icon7), "list-add");
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(icon7), TRUE);
	g_signal_connect(icon7, "clicked", G_CALLBACK(update_widgets), NULL);

	icon8 = gtk_toggle_button_new();
	gtk_button_set_icon_name(GTK_BUTTON(icon8), "list-remove");
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(icon8), FALSE);
	gtk_widget_add_css_class(icon8, "flat");
	g_signal_connect(icon8, "clicked", G_CALLBACK(update_widgets), NULL);

	icon9 = gtk_toggle_button_new();
	gtk_button_set_icon_name(GTK_BUTTON(icon9), "window-close");
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(icon9), FALSE);
	gtk_widget_set_sensitive(icon9, FALSE);

	// GTK_ENTRY
	toolbarentry = gtk_entry_new();
	gtk_entry_set_placeholder_text(GTK_ENTRY(toolbarentry), "...");
	gtk_widget_set_visible(toolbarentry, FALSE);
	gtk_widget_set_valign(toolbarentry, GTK_ALIGN_CENTER);
	gtk_widget_set_vexpand(toolbarentry, FALSE);

	// GTK_PROGRESS_BAR
	progress8 = gtk_progress_bar_new();
	gtk_widget_set_size_request(progress8, 140, 1);
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress8), 0);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progress8), GTK_ORIENTATION_HORIZONTAL);
	gtk_widget_set_visible(progress8, FALSE);
	gtk_widget_set_valign(progress8, GTK_ALIGN_CENTER);
	gtk_widget_set_halign(progress8, GTK_ALIGN_END);

	// layout
	add_to(root, icon1, FALSE, FALSE, 0, 0);
	add_to(root, icon2, FALSE, FALSE, 0, 0);
	add_to(root, icon3, FALSE, FALSE, 0, 0);
	add_to(root, SEPV, FALSE, FALSE, 0, 0);
	add_to(root, icon4, FALSE, FALSE, 0, 0);
	add_to(root, icon5, FALSE, FALSE, 0, 0);
	add_to(root, icon6, FALSE, FALSE, 0, 0);
	add_to(root, SEPV, FALSE, FALSE, 0, 0);
	add_to(root, icon7, FALSE, FALSE, 0, 0);
	add_to(root, icon8, FALSE, FALSE, 0, 0);
	add_to(root, icon9, FALSE, FALSE, 0, 0);
	add_to(root, toolbarentry, FALSE, FALSE, 0, 0);
	add_to(root, progress8, FALSE, FALSE, 0, 0);
	gtk_widget_set_hexpand(progress8, TRUE);
}

static void create_entries(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_entries()\n");

	GtkWidget *combo1, *combo2, *combo3, *combo4, *entry1, *entry2, *entry3, *entry4;

	// GTK_DROP_DOWN
	combo1 = gtk_drop_down_new_from_strings((const char * const[]) { "Drop down 1", "Drop down 2", NULL });
	gtk_drop_down_set_enable_search(GTK_DROP_DOWN(combo1), TRUE);
	gtk_drop_down_set_selected(GTK_DROP_DOWN(combo1), 0);

	combo2 = gtk_drop_down_new_from_strings((const char * const[]) { "Drop down 1", "Drop down 2", NULL });
	gtk_drop_down_set_selected(GTK_DROP_DOWN(combo2), 0);
	gtk_widget_set_sensitive(combo2, FALSE);

	combo3 = gtk_drop_down_new_from_strings((const char * const[]) { "Drop down 1", "Drop down 2", NULL });
	gtk_drop_down_set_selected(GTK_DROP_DOWN(combo3), 0);

	combo4 = gtk_drop_down_new_from_strings((const char * const[]) { "Drop down 1", "Drop down 2", NULL });
	gtk_drop_down_set_selected(GTK_DROP_DOWN(combo4), 0);
	gtk_widget_set_sensitive(combo4, FALSE);

	// GTK_ENTRY
	entry1 = gtk_entry_new();
	gtk_editable_set_text(GTK_EDITABLE(entry1), "Entry");
	gtk_entry_set_placeholder_text(GTK_ENTRY(entry1), "Placeholder");

	entry2 = gtk_entry_new();
	gtk_editable_set_text(GTK_EDITABLE(entry2), "Entry");
	gtk_widget_set_sensitive(entry2, FALSE);

	entry3 = gtk_entry_new();
	gtk_editable_set_text(GTK_EDITABLE(entry3), "Entry");
	gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry3), GTK_ENTRY_ICON_PRIMARY, "edit-clear");
	gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry3), GTK_ENTRY_ICON_SECONDARY, "edit-find");
	gtk_entry_set_placeholder_text(GTK_ENTRY(entry3), "Placeholder");
	g_signal_connect(entry3, "icon-press", G_CALLBACK(clear_entry), NULL);

	entry4 = gtk_entry_new();
	gtk_editable_set_text(GTK_EDITABLE(entry4), "Entry");
	gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry4), GTK_ENTRY_ICON_PRIMARY, "edit-clear");
	gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry4), GTK_ENTRY_ICON_SECONDARY, "edit-find");
	gtk_widget_set_sensitive(entry4, FALSE);

	// layout
	add_to(root, combo1, FALSE, FALSE, 0, 0);
	add_to(root, combo2, FALSE, FALSE, 0, 0);
	add_to(root, combo3, FALSE, FALSE, 0, 0);
	add_to(root, combo4, FALSE, FALSE, 0, 0);
	add_to(root, entry1, FALSE, FALSE, 0, 0);
	add_to(root, entry2, FALSE, FALSE, 0, 0);
	add_to(root, entry3, FALSE, FALSE, 0, 0);
	add_to(root, entry4, FALSE, FALSE, 0, 0);
}

static void create_spinbuttons(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_spinbuttons()\n");

	GtkWidget *spinbutton1, *spinbutton2;

	// GTK_SPIN_BUTTON
	spinbutton1 = gtk_spin_button_new_with_range(-100, 100, 1);
	gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton1), 1);

	spinbutton2 = gtk_spin_button_new_with_range(-100, 100, 1);
	gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinbutton2), 1);
	gtk_widget_set_sensitive(spinbutton2, FALSE);

	// layout
	add_to(root, spinbutton1, FALSE, FALSE, 0, 0);
	add_to(root, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root, spinbutton2, FALSE, FALSE, 0, 0);
}

static void create_checkbuttons(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_checkbuttons()\n");

	GtkWidget *checkbutton1, *checkbutton2, *checkbutton3, *checkbutton4, *checkbutton5, *checkbutton6;

	// GTK_CHECK_BUTTON
	checkbutton1 = gtk_check_button_new_with_label("Check btn 1");

	checkbutton2 = gtk_check_button_new_with_label("Check btn 2");
	gtk_check_button_set_active(GTK_CHECK_BUTTON(checkbutton2), TRUE);

	checkbutton3 = gtk_check_button_new_with_label("Check btn 3");
	gtk_check_button_set_inconsistent(GTK_CHECK_BUTTON(checkbutton3), TRUE);

	checkbutton4 = gtk_check_button_new_with_label("Check btn 4");
	gtk_widget_set_sensitive(checkbutton4, FALSE);

	checkbutton5 = gtk_check_button_new_with_label("Check btn 5");
	gtk_check_button_set_active(GTK_CHECK_BUTTON(checkbutton5), TRUE);
	gtk_widget_set_sensitive(checkbutton5, FALSE);

	checkbutton6 = gtk_check_button_new_with_label("Check btn 6");
	gtk_check_button_set_inconsistent(GTK_CHECK_BUTTON(checkbutton6), TRUE);
	gtk_widget_set_sensitive(checkbutton6, FALSE);

	// layout
	add_to(root, checkbutton1, FALSE, FALSE, 0, 0);
	add_to(root, checkbutton2, FALSE, FALSE, 0, 0);
	add_to(root, checkbutton3, FALSE, FALSE, 0, 0);
	add_to(root, checkbutton4, FALSE, FALSE, 0, 0);
	add_to(root, checkbutton5, FALSE, FALSE, 0, 0);
	add_to(root, checkbutton6, FALSE, FALSE, 0, 0);
}

static void create_radiobuttons(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_radiobuttons()\n");

	GtkWidget *radiobutton1, *radiobutton2, *radiobutton3, *radiobutton4, *radiobutton5, *radiobutton6;

	// GTK_RADIO_BUTTON
	radiobutton1 = gtk_check_button_new_with_label("Radio btn 1");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton1), NULL);

	radiobutton2 = gtk_check_button_new_with_label("Radio btn 2");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton2), GTK_CHECK_BUTTON(radiobutton1));
	gtk_check_button_set_active(GTK_CHECK_BUTTON(radiobutton2), TRUE);

	radiobutton3 = gtk_check_button_new_with_label("Radio btn 3");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton3), GTK_CHECK_BUTTON(radiobutton1));
	gtk_check_button_set_inconsistent(GTK_CHECK_BUTTON(radiobutton3), TRUE);

	radiobutton4 = gtk_check_button_new_with_label("Radio btn 4");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton4), NULL);
	gtk_widget_set_sensitive(radiobutton4, FALSE);

	radiobutton5 = gtk_check_button_new_with_label("Radio btn 5");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton5), GTK_CHECK_BUTTON(radiobutton4));
	gtk_check_button_set_active(GTK_CHECK_BUTTON(radiobutton5), TRUE);
	gtk_widget_set_sensitive(radiobutton5, FALSE);

	radiobutton6 = gtk_check_button_new_with_label("Radio btn 6");
	gtk_check_button_set_group(GTK_CHECK_BUTTON(radiobutton6), GTK_CHECK_BUTTON(radiobutton4));
	gtk_check_button_set_inconsistent(GTK_CHECK_BUTTON(radiobutton6), TRUE);
	gtk_widget_set_sensitive(radiobutton6, FALSE);

	// layout
	add_to(root, radiobutton1, FALSE, FALSE, 0, 0);
	add_to(root, radiobutton2, FALSE, FALSE, 0, 0);
	add_to(root, radiobutton3, FALSE, FALSE, 0, 0);
	add_to(root, radiobutton4, FALSE, FALSE, 0, 0);
	add_to(root, radiobutton5, FALSE, FALSE, 0, 0);
	add_to(root, radiobutton6, FALSE, FALSE, 0, 0);
}

static void create_otherbuttons(GtkWidget *root1, GtkWidget *root2, GtkWidget *root3, GtkWidget *root4, GtkWidget *root5) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_otherbuttons()\n");

	GtkWidget *button1, *button2, *button3, *button4, *button5, *button6, *button7, *button8, *button9;
	GtkWidget *button10, *button11, *button12, *button13, *button14, *button17;

	// GTK_BUTTON
	button1 = gtk_button_new_with_label("Button 1");

	button2 = gtk_button_new_with_label("Button 2");
	gtk_widget_set_sensitive(button2, FALSE);

	button3 = gtk_toggle_button_new_with_label("Button 3");
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(button3), TRUE);

	button4 = gtk_toggle_button_new_with_label("Button 4");
	gtk_widget_set_sensitive(button4, FALSE);

	// GTK_COLOR_DIALOG_BUTTON or GTK_COLOR_BUTTON
	#if GTK_CHECK_VERSION (4,10,0)
		button5 = gtk_color_dialog_button_new(gtk_color_dialog_new());
		gtk_widget_set_tooltip_text(button5, _app("Choose a color"));
	#else
		button5 = gtk_color_button_new();
		gtk_widget_set_tooltip_text(button5, _app("Choose a color"));
	#endif
	g_signal_connect_swapped(gtk_settings_get_default(), "notify::gtk-theme-name", G_CALLBACK(update_color_button), button5);
	update_color_button(button5);

	// GTK_FONT_DIALOG_BUTTON or GTK_FONT_BUTTON
	#if GTK_CHECK_VERSION (4,10,0)
		button6 = gtk_font_dialog_button_new(gtk_font_dialog_new());
		find_and_update_labels(button6);
		gtk_widget_set_size_request(button6, 186, -1); // The 186
		gtk_widget_set_tooltip_text(button6, _app("Choose a font"));
	#else
		button6 = gtk_font_button_new();
		find_and_update_labels(button6);
		gtk_widget_set_size_request(button6, 186, -1); // The 186
		gtk_widget_set_tooltip_text(button6, _app("Choose a font"));
	#endif

	// GTK_BUTTON
	button7 = gtk_button_new_with_label(_app("Choose a file"));
	gtk_widget_add_css_class(button7, "awf-cheatcode-filebtn");
	g_signal_connect(button7, "clicked", G_CALLBACK(dialog_open), NULL);

	button8 = gtk_button_new_with_label(_app("Choose a folder"));
	gtk_widget_add_css_class(button8, "awf-cheatcode-folderbtn");
	g_signal_connect(button8, "clicked", G_CALLBACK(dialog_open), NULL);

	// GTK_SWITCH (for GTK_OPTION_MENU)
	button9 = gtk_switch_new();
	gtk_switch_set_active(GTK_SWITCH(button9), TRUE);

	button10 = gtk_switch_new();
	gtk_switch_set_active(GTK_SWITCH(button10), TRUE);
	gtk_widget_set_sensitive(button10, FALSE);

	button11 = gtk_switch_new();
	gtk_switch_set_active(GTK_SWITCH(button11), FALSE);

	button12 = gtk_switch_new();
	gtk_switch_set_active(GTK_SWITCH(button12), FALSE);
	gtk_widget_set_sensitive(button12, FALSE);

	// GTK_LINK_BUTTON
	button13 = gtk_link_button_new_with_label("https://github.com/luigifab/awf-extended", "Link button");

	button14 = gtk_link_button_new_with_label("https://github.com/luigifab/awf-extended", "Link button");
	gtk_widget_set_sensitive(button14, FALSE);

	// GTK_VOLUME_BUTTON
	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+

	button15 = gtk_volume_button_new();
	gtk_scale_button_set_value(GTK_SCALE_BUTTON(button15), 0.5);

	button16 = gtk_volume_button_new();
	gtk_scale_button_set_value(GTK_SCALE_BUTTON(button16), 0);
	gtk_widget_set_sensitive(button16, FALSE);

	G_GNUC_END_IGNORE_DEPRECATIONS

	// GTK_MENU_BUTTON
	button17 = gtk_menu_button_new();
	gtk_menu_button_set_icon_name(GTK_MENU_BUTTON(button17), "open-menu-symbolic");
	GMenuItem *menuitem;
	GMenu *menu = g_menu_new();
	g_menu_append_item(menu, menuitem = g_menu_item_new("Popover item 1", NULL));
	g_object_unref(menuitem);
	g_menu_append_item(menu, menuitem = g_menu_item_new("Popover item 2", NULL));
	g_object_unref(menuitem);
	g_menu_append_item(menu, menuitem = g_menu_item_new("Popover item 3", NULL));
	g_object_unref(menuitem);
	gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(button17), G_MENU_MODEL(menu));
	g_object_unref(menu);

	// layout
	add_to(root1, button1, FALSE, FALSE, 0, 0);
	add_to(root1, button2, FALSE, FALSE, 0, 0);
	add_to(root1, button3, FALSE, FALSE, 0, 0);
	add_to(root1, button4, FALSE, FALSE, 0, 0);
	add_to(root1, button5, FALSE, FALSE, 0, 0);
	add_to(root1, button6, FALSE, FALSE, 0, 0);
	add_to(root1, button7, FALSE, FALSE, 0, 0);
	add_to(root1, button8, FALSE, FALSE, 0, 0);
	add_to(root2, button9, FALSE, FALSE, 0, 0);
	add_to(root2, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root2, button10, FALSE, FALSE, 0, 0);
	add_to(root3, button11, FALSE, FALSE, 0, 0);
	add_to(root3, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root3, button12, FALSE, FALSE, 0, 0);
	add_to(root4, button13, FALSE, FALSE, 0, 0);
	add_to(root4, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root4, button14, FALSE, FALSE, 0, 0);
	add_to(root5, button15, FALSE, FALSE, 0, 0);
	add_to(root5, button16, FALSE, FALSE, 0, 0);
	add_to(root5, button17, FALSE, FALSE, 0, 0);
}

static void create_progressbars(GtkWidget *root1, GtkWidget *root2, GtkWidget *root3, GtkWidget *root4) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_progressbars()\n");

	// GTK_PROGRESS_BAR
	progress1 = gtk_progress_bar_new();
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress1), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progress1), GTK_ORIENTATION_HORIZONTAL);

	progress2 = gtk_progress_bar_new();
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress2), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progress2), GTK_ORIENTATION_HORIZONTAL);
	gtk_progress_bar_set_inverted(GTK_PROGRESS_BAR(progress2), TRUE);

	progress3 = gtk_progress_bar_new();
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress3), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progress3), GTK_ORIENTATION_VERTICAL);
	gtk_widget_set_size_request(progress3, -1, 100); // The 100

	progress4 = gtk_progress_bar_new();
	gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress4), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(progress4), GTK_ORIENTATION_VERTICAL);
	gtk_progress_bar_set_inverted(GTK_PROGRESS_BAR(progress4), TRUE);

	// GTK_SCALE
	scale1 = create_horizontal_scale(50, FALSE, FALSE, GTK_POS_TOP);
	g_signal_connect(scale1, "value_changed", G_CALLBACK(update_values), NULL);

	scale2 = create_horizontal_scale(50, FALSE, TRUE, GTK_POS_TOP);
	g_signal_connect(scale2, "value_changed", G_CALLBACK(update_values), NULL);

	scale3 = create_vertical_scale(50, FALSE, FALSE, GTK_POS_TOP);
	g_signal_connect(scale3, "value_changed", G_CALLBACK(update_values), NULL);

	scale4 = create_vertical_scale(50, FALSE, TRUE, GTK_POS_TOP);
	g_signal_connect(scale4, "value_changed", G_CALLBACK(update_values), NULL);

	scale5 = create_vertical_scale(50, FALSE, FALSE, GTK_POS_TOP);
	update_marks(GTK_SCALE(scale5), FALSE, GTK_POS_LEFT);
	g_signal_connect(scale5, "value_changed", G_CALLBACK(update_values), NULL);

	scale6 = create_vertical_scale(50, FALSE, TRUE, GTK_POS_TOP);
	update_marks(GTK_SCALE(scale6), FALSE, GTK_POS_RIGHT);
	g_signal_connect(scale6, "value_changed", G_CALLBACK(update_values), NULL);

	// GTK_LEVEL_BAR
	levelbar1 = gtk_level_bar_new();
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar1), GTK_LEVEL_BAR_MODE_CONTINUOUS);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar1), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(levelbar1), GTK_ORIENTATION_VERTICAL);

	levelbar2 = gtk_level_bar_new();
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar2), GTK_LEVEL_BAR_MODE_CONTINUOUS);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar2), 0.5);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(levelbar2), GTK_ORIENTATION_VERTICAL);
	gtk_level_bar_set_inverted(GTK_LEVEL_BAR(levelbar2), TRUE);

	levelbar3 = gtk_level_bar_new_for_interval(0, 5);
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar3), GTK_LEVEL_BAR_MODE_DISCRETE);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar3), 2);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(levelbar3), GTK_ORIENTATION_VERTICAL);

	levelbar4 = gtk_level_bar_new_for_interval(0, 5);
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar4), GTK_LEVEL_BAR_MODE_DISCRETE);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar4), 2);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(levelbar4), GTK_ORIENTATION_VERTICAL);
	gtk_level_bar_set_inverted(GTK_LEVEL_BAR(levelbar4), TRUE);

	levelbar5 = gtk_level_bar_new();
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar5), GTK_LEVEL_BAR_MODE_CONTINUOUS);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar5), 0.5);

	levelbar6 = gtk_level_bar_new();
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar6), GTK_LEVEL_BAR_MODE_CONTINUOUS);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar6), 0.5);
	gtk_level_bar_set_inverted(GTK_LEVEL_BAR(levelbar6), TRUE);

	levelbar7 = gtk_level_bar_new_for_interval(0, 5);
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar7), GTK_LEVEL_BAR_MODE_DISCRETE);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar7), 2);

	levelbar8 = gtk_level_bar_new_for_interval(0, 5);
	gtk_level_bar_set_mode(GTK_LEVEL_BAR(levelbar8), GTK_LEVEL_BAR_MODE_DISCRETE);
	gtk_level_bar_set_value(GTK_LEVEL_BAR(levelbar8), 2);
	gtk_level_bar_set_inverted(GTK_LEVEL_BAR(levelbar8), TRUE);

	// layout
	add_to(root1, progress1, FALSE, FALSE, 0, 0);
	add_to(root1, progress2, FALSE, FALSE, 0, 0);
	add_to(root1, scale1, FALSE, FALSE, 0, 0);
	add_to(root1, scale2, FALSE, FALSE, 0, 0);
	add_to(root2, progress3, FALSE, FALSE, 0, 0);
	add_to(root2, progress4, FALSE, FALSE, 0, 0);
	add_to(root2, levelbar1, FALSE, FALSE, 0, 0);
	add_to(root2, levelbar2, FALSE, FALSE, 0, 0);
	add_to(root2, levelbar3, FALSE, FALSE, 0, 0);
	add_to(root2, levelbar4, FALSE, FALSE, 0, 0);
	add_to(root3, scale3, FALSE, FALSE, 0, 0);
	add_to(root3, scale5, FALSE, FALSE, 0, 0);
	add_to(root3, scale6, FALSE, FALSE, 0, 0);
	add_to(root3, scale4, FALSE, FALSE, 0, 0);
	add_to(root4, levelbar5, FALSE, FALSE, 0, 0);
	add_to(root4, levelbar6, FALSE, FALSE, 0, 0);
	add_to(root4, levelbar7, FALSE, FALSE, 0, 0);
	add_to(root4, levelbar8, FALSE, FALSE, 0, 0);
}

static void create_labels(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_labels()\n");

	GtkWidget *label1, *label2;

	// GTK_LABEL
	label1 = gtk_label_new("Label 1");

	label2 = gtk_label_new("Label 2");
	gtk_widget_set_sensitive(label2, FALSE);

	// layout
	add_to(root, label1, FALSE, FALSE, 0, 0);
	add_to(root, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root, label2, FALSE, FALSE, 0, 0);
	add_to(root, BOXH, TRUE, TRUE, 0, 0); // empty space
}

static void create_spinners(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_spinners()\n");

	GtkWidget *spinner1, *spinner2;

	// GTK_SPINNER
	spinner1 = gtk_spinner_new();
	gtk_widget_set_size_request(spinner1, 20, 20);

	spinner2 = gtk_spinner_new();
	gtk_widget_set_size_request(spinner2, 20, 20);
	gtk_widget_set_sensitive(spinner2, FALSE);
	//gtk_spinner_start(GTK_SPINNER(spinner2));

	// layout
	add_to(root, spinner1, FALSE, FALSE, 0, 0);
	add_to(root, BOXH, TRUE, TRUE, 0, 0); // empty space
	add_to(root, spinner2, FALSE, FALSE, 0, 0);
	add_to(root, BOXH, TRUE, TRUE, 0, 0); // empty space
}

static void create_expander(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_expander()\n");

	GtkWidget *expander, *scrolledWindow, *tv;
	GtkTextBuffer *buffer;
	gchar *text;

	// GTK_EXPANDER
	expander = gtk_expander_new(_app("More..."));
	gtk_expander_set_expanded(GTK_EXPANDER(expander), TRUE);

	// GTK_SCROLLED_WINDOW
	scrolledWindow = gtk_scrolled_window_new();
	gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolledWindow), GTK_POLICY_AUTOMATIC, GTK_POLICY_ALWAYS);
	gtk_widget_set_size_request(scrolledWindow, -1, 120);

	const gchar *config = g_getenv("GTK_OVERLAY_SCROLLING");
	if (config && (strcmp(config, "0") == 0)) {
		gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(scrolledWindow), FALSE);
		gtk_widget_add_css_class(gtk_scrolled_window_get_hscrollbar(GTK_SCROLLED_WINDOW(scrolledWindow)), "discrete");
		gtk_widget_add_css_class(gtk_scrolled_window_get_vscrollbar(GTK_SCROLLED_WINDOW(scrolledWindow)), "discrete");
	}

	// GTK_TEXT_VIEW
	tv = gtk_text_view_new();
	gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(tv), GTK_WRAP_WORD);
	text = g_strdup_printf("%s %s", _app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."), _app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."));
	buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(tv));
	gtk_text_buffer_set_text(GTK_TEXT_BUFFER(buffer), text, -1);
	g_free(text);

	// layout
	gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolledWindow), tv);
	gtk_expander_set_child(GTK_EXPANDER(expander), scrolledWindow);
	add_to(root, expander, FALSE, FALSE, 0, 0);
}

static void create_frames(GtkWidget *root1, GtkWidget *root2) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_frames()\n");

	GtkWidget *frame1, *frame2, *frame3, *frame4;

	// GTK_FRAME
	frame1 = gtk_frame_new("Frame (shadow in)");
	gtk_widget_add_css_class(frame1, "border-inset");

	frame2 = gtk_frame_new("Frame (shadow out)");
	gtk_widget_add_css_class(frame2, "border-outset");

	frame3 = gtk_frame_new("Frame (shadow etched in)");
	gtk_widget_add_css_class(frame3, "border-groove");

	frame4 = gtk_frame_new("Frame (shadow etched out)");
	gtk_widget_add_css_class(frame4, "border-ridge");
	gtk_widget_set_sensitive(frame4, FALSE);

	// layout
	add_to(root1, frame1, TRUE, TRUE, 0, 0);
	add_to(root1, frame2, TRUE, TRUE, 0, 0);
	add_to(root2, frame3, TRUE, TRUE, 0, 0);
	add_to(root2, frame4, TRUE, TRUE, 0, 0);
}

static void create_notebooks(GtkWidget *root1, GtkWidget *root2) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_notebooks()\n");

	// GTK_NOTEBOOK
	notebook1 = gtk_notebook_new();
	gtk_notebook_popup_enable(GTK_NOTEBOOK(notebook1));
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook1), FALSE);
	gtk_notebook_set_tab_pos(GTK_NOTEBOOK(notebook1), GTK_POS_TOP);
		create_notebook_tab(notebook1, "Tab1", NULL, FALSE);
		create_notebook_tab(notebook1, "Tab2", NULL, FALSE);
		create_notebook_tab(notebook1, "Tab3", NULL, TRUE);
		create_notebook_tab(notebook1, "Tab4", NULL, TRUE);

	notebook2 = gtk_notebook_new();
	gtk_notebook_popup_enable(GTK_NOTEBOOK(notebook2));
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook2), FALSE);
	gtk_notebook_set_tab_pos(GTK_NOTEBOOK(notebook2), GTK_POS_BOTTOM);
		create_notebook_tab(notebook2, "Tab1", NULL, FALSE);
		create_notebook_tab(notebook2, "Tab2", NULL, FALSE);
		create_notebook_tab(notebook2, "Tab3", NULL, TRUE);
		create_notebook_tab(notebook2, "Tab4", NULL, TRUE);

	notebook3 = gtk_notebook_new();
	gtk_notebook_popup_enable(GTK_NOTEBOOK(notebook3));
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook3), FALSE);
	gtk_notebook_set_tab_pos(GTK_NOTEBOOK(notebook3), GTK_POS_LEFT);
		create_notebook_tab(notebook3, "T1",   NULL, FALSE);
		create_notebook_tab(notebook3, "Tab2", NULL, FALSE);
		create_notebook_tab(notebook3, "T3b",  NULL, TRUE);
		create_notebook_tab(notebook3, "T4",   NULL, TRUE);

	notebook4 = gtk_notebook_new();
	gtk_notebook_popup_enable(GTK_NOTEBOOK(notebook4));
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook4), FALSE);
	gtk_notebook_set_tab_pos(GTK_NOTEBOOK(notebook4), GTK_POS_RIGHT);
		create_notebook_tab(notebook4, "T1",   NULL, FALSE);
		create_notebook_tab(notebook4, "Tab2", NULL, FALSE);
		create_notebook_tab(notebook4, "T3b",  NULL, TRUE);
		create_notebook_tab(notebook4, "T4",   NULL, TRUE);

	// layout
	add_to(root1, notebook1, TRUE, TRUE, 0, 0);
	add_to(root1, notebook2, TRUE, TRUE, 0, 0);
	add_to(root2, notebook3, TRUE, TRUE, 0, 0);
	add_to(root2, notebook4, TRUE, TRUE, 0, 0);
}

static void create_notebook_tab(GtkWidget *notebook, gchar *text, GtkWidget *content, gboolean close) {

	GtkWidget *headbtn = BOXH, *btn;
	gtk_widget_set_hexpand(headbtn, FALSE);
	gtk_widget_set_vexpand(headbtn, FALSE);
	add_to(headbtn, gtk_label_new(text), TRUE, TRUE, 0, 0);

	// GTK_BUTTON
	if (close) {
		btn = gtk_button_new_from_icon_name("window-close");
		gtk_button_set_has_frame(GTK_BUTTON(btn), FALSE);
		gtk_widget_set_focus_on_click(btn, FALSE);
		add_to(headbtn, btn, FALSE, FALSE, 0, 0);
	}

	if (!content)
		content = BOXV;

	gtk_notebook_append_page(GTK_NOTEBOOK(notebook), content, headbtn);
	gtk_notebook_set_tab_reorderable(GTK_NOTEBOOK(notebook), content, TRUE);

	// gtk-scroll-tabs for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	GtkEventController *event;
	event = gtk_event_controller_scroll_new(GTK_EVENT_CONTROLLER_SCROLL_BOTH_AXES | GTK_EVENT_CONTROLLER_SCROLL_DISCRETE);
	g_signal_connect(event, "scroll", G_CALLBACK(on_scrolltabs), notebook);
	gtk_widget_add_controller(gtk_widget_get_parent(headbtn), event);
}

static void create_treeview(GtkWidget *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_treeview()\n");

	GtkWidget *view;
	GtkCellRenderer *renderer;
	int idx = 0;

	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+
	GtkTreeStore *store = gtk_tree_store_new(11, G_TYPE_INT, G_TYPE_BOOLEAN, G_TYPE_BOOLEAN, G_TYPE_STRING, G_TYPE_DOUBLE, G_TYPE_DOUBLE, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN, G_TYPE_BOOLEAN);

	// data
	create_treeview_row(store, 1,  FALSE, "Text 1.1",  0,   "Text 1.2",  "document-open");
	create_treeview_row(store, 2,  TRUE,  "Text 2.1",  10,  "Text 2.2",  "document-save");
	create_treeview_row(store, 3,  FALSE, "Text 3.1",  20,  "Text 3.2",  "document-save-as");
	create_treeview_row(store, 4,  TRUE,  "Text 4.1",  30,  "Text 4.2",  "view-refresh");
	create_treeview_row(store, 5,  FALSE, "Text 5.1",  40,  "Text 5.2",  "edit-cut");
	create_treeview_row(store, 6,  TRUE,  "Text 6.1",  50,  "Text 6.2",  "help-contents");
	create_treeview_row(store, 7,  FALSE, "Text 7.1",  60,  "Text 7.2",  "document-open");
	create_treeview_row(store, 8,  TRUE,  "Text 8.1",  70,  "Text 8.2",  "document-save");
	create_treeview_row(store, 9,  FALSE, "Text 9.1",  80,  "Text 9.2",  "document-save-as");
	create_treeview_row(store, 10, TRUE,  "Text 10.1", 90,  "Text 10.2", "view-refresh");
	create_treeview_row(store, 11, FALSE, "Text 11.1", 100, "Text 11.2", "edit-cut");

	// columns
	view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
	gtk_tree_view_set_reorderable(GTK_TREE_VIEW(view), FALSE); // rows
	gtk_tree_view_set_show_expanders(GTK_TREE_VIEW(view), FALSE);
	gtk_tree_view_set_headers_clickable(GTK_TREE_VIEW(view), TRUE);
	gtk_tree_sortable_set_sort_column_id(GTK_TREE_SORTABLE(store), 0, GTK_SORT_ASCENDING);
	g_object_unref(G_OBJECT(store));

	renderer = gtk_cell_renderer_text_new();
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "i", renderer, "text", idx, NULL);
	gtk_tree_view_column_set_sort_column_id(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), idx);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	g_object_set(renderer, "editable", TRUE, NULL);

	idx = 1;
	renderer = gtk_cell_renderer_toggle_new();
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "c", renderer, "active", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_min_width(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), 20);

	idx = 2;
	renderer = gtk_cell_renderer_toggle_new();
	gtk_cell_renderer_toggle_set_radio(GTK_CELL_RENDERER_TOGGLE(renderer), TRUE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "r", renderer, "active", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_min_width(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), 20);

	idx = 3;
	renderer = gtk_cell_renderer_text_new();
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Text", renderer, "text", idx, NULL);
	gtk_tree_view_column_set_sort_column_id(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), idx);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	g_object_set(renderer, "editable", TRUE, NULL);

	idx = 4;
	renderer = gtk_cell_renderer_progress_new();
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Progress", renderer, "value", idx, NULL);
	gtk_tree_view_column_set_sort_column_id(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), idx);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);

	idx = 5;
	renderer = gtk_cell_renderer_progress_new();
	gtk_cell_renderer_set_sensitive(renderer, FALSE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Progress", renderer, "value", idx, NULL);
	gtk_tree_view_column_set_sort_column_id(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), idx);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);

	idx = 6;
	renderer = gtk_cell_renderer_text_new();
	gtk_cell_renderer_set_sensitive(renderer, FALSE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Text", renderer, "text", idx, NULL);
	gtk_tree_view_column_set_sort_column_id(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), idx);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);

	idx = 7;
	renderer = gtk_cell_renderer_pixbuf_new();
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Icon", renderer, "icon-name", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);

	idx = 8;
	renderer = gtk_cell_renderer_pixbuf_new();
	gtk_cell_renderer_set_sensitive(renderer, FALSE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "Icon", renderer, "icon-name", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);

	idx = 9;
	renderer = gtk_cell_renderer_toggle_new();
	gtk_cell_renderer_set_sensitive(renderer, FALSE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "c", renderer, "active", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_min_width(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), 20);

	idx = 10;
	renderer = gtk_cell_renderer_toggle_new();
	gtk_cell_renderer_set_sensitive(renderer, FALSE);
	gtk_cell_renderer_toggle_set_radio(GTK_CELL_RENDERER_TOGGLE(renderer), TRUE);
	gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(view), idx, "r", renderer, "active", idx, NULL);
	gtk_tree_view_column_set_reorderable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_resizable(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), TRUE);
	gtk_tree_view_column_set_min_width(gtk_tree_view_get_column(GTK_TREE_VIEW(view), idx), 20);

	// colors for lines with gtk4-classic

	G_GNUC_END_IGNORE_DEPRECATIONS

	// scrolled window
	treescroll = gtk_scrolled_window_new();
	const gchar *config = g_getenv("GTK_OVERLAY_SCROLLING");
	if (config && (strcmp(config, "0") == 0))
		gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(treescroll), FALSE);

	gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(treescroll), GTK_POLICY_ALWAYS, GTK_POLICY_ALWAYS);
	gtk_widget_set_size_request(treescroll, 200, 200); // The 200
	gtk_widget_set_size_request(view, 200, 200); // The 200

	gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(treescroll), view);
	add_to(root, treescroll, FALSE, FALSE, 0, 0);
}

static void create_treeview_row(GtkTreeStore *store, int a, gboolean b, gchar *c, gdouble d, gchar *e, gchar *f) {

	G_GNUC_BEGIN_IGNORE_DEPRECATIONS // GTK 4.10+

	GtkTreeIter iter;
	gtk_tree_store_append(store, &iter, NULL);
	gtk_tree_store_set(store, &iter, 0, a, 1, b, 2, b, 3, c, 4, d, 5, d, 6, e, 7, f, 8, f, 9, b, 10, b, -1);

	G_GNUC_END_IGNORE_DEPRECATIONS
}

static void create_scales(GtkWidget *notebook, gchar *text, int position) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_scales()\n");

	GtkWidget *hbox = BOXH;
	GtkWidget *vbox1 = BOXV, *vbox2 = BOXV, *vbox3 = BOXV, *hboxa = BOXH, *hboxb = BOXH;
	GtkWidget *scale1v, *scale2v, *scale3v, *scale4v, *scale5v, *scale6v, *scale7v, *scale8v, *scale9v, *scale10v, *scale11v, *scale12v;
	GtkWidget *scale1h, *scale2h, *scale3h, *scale4h, *scale5h, *scale6h, *scale7h, *scale8h, *scale9h, *scale10h, *scale11h, *scale12h;
	gdouble value = gtk_range_get_value(GTK_RANGE(scale1));

	gtk_widget_set_margin_top(hbox, 12);
	gtk_widget_set_margin_bottom(hbox, 12);
	gtk_widget_set_margin_start(hbox, 12);
	gtk_widget_set_margin_end(hbox, 12);

	// vertical scales
	scale1v = create_vertical_scale(value, FALSE, FALSE, position);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale1v, "top");

	scale2v = create_vertical_scale(value, FALSE, FALSE, position);
	update_marks(GTK_SCALE(scale2v), FALSE, GTK_POS_LEFT);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale2v, "top");

	scale3v = create_vertical_scale(value, FALSE, FALSE, position);
	update_marks(GTK_SCALE(scale3v), TRUE, GTK_POS_LEFT);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale3v, "top");

	scale4v = create_vertical_scale(value, TRUE, FALSE, position);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale4v, "top");

	scale5v = create_vertical_scale(value, TRUE, FALSE, position);
	update_marks(GTK_SCALE(scale5v), FALSE, GTK_POS_LEFT);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale5v, "top");

	scale6v = create_vertical_scale(value, TRUE, FALSE, position);
	update_marks(GTK_SCALE(scale6v), TRUE, GTK_POS_LEFT);
	if (gtk_widget_get_direction(window) == GTK_TEXT_DIR_RTL) // @todo bottom instead of top
		gtk_widget_add_css_class(scale6v, "top");

	scale7v = create_vertical_scale(value, FALSE, TRUE, position);

	scale8v = create_vertical_scale(value, FALSE, TRUE, position);
	update_marks(GTK_SCALE(scale8v), FALSE, GTK_POS_RIGHT);

	scale9v = create_vertical_scale(value, FALSE, TRUE, position);
	update_marks(GTK_SCALE(scale9v), TRUE, GTK_POS_RIGHT);

	scale10v = create_vertical_scale(value, TRUE, TRUE, position);

	scale11v = create_vertical_scale(value, TRUE, TRUE, position);
	update_marks(GTK_SCALE(scale11v), FALSE, GTK_POS_RIGHT);

	scale12v = create_vertical_scale(value, TRUE, TRUE, position);
	update_marks(GTK_SCALE(scale12v), TRUE, GTK_POS_RIGHT);

	// horizontal scales
	scale1h = create_horizontal_scale(value, FALSE, FALSE, position);

	scale2h = create_horizontal_scale(value, FALSE, FALSE, position);
	update_marks(GTK_SCALE(scale2h), FALSE, GTK_POS_TOP);

	scale3h = create_horizontal_scale(value, FALSE, FALSE, position);
	update_marks(GTK_SCALE(scale3h), TRUE, GTK_POS_TOP);

	scale4h = create_horizontal_scale(value, TRUE, FALSE, position);

	scale5h = create_horizontal_scale(value, TRUE, FALSE, position);
	update_marks(GTK_SCALE(scale5h), FALSE, GTK_POS_TOP);

	scale6h = create_horizontal_scale(value, TRUE, FALSE, position);
	update_marks(GTK_SCALE(scale6h), TRUE, GTK_POS_TOP);

	scale7h = create_horizontal_scale(value, FALSE, TRUE, position);

	scale8h = create_horizontal_scale(value, FALSE, TRUE, position);
	update_marks(GTK_SCALE(scale8h), FALSE, GTK_POS_BOTTOM);

	scale9h = create_horizontal_scale(value, FALSE, TRUE, position);
	update_marks(GTK_SCALE(scale9h), TRUE, GTK_POS_BOTTOM);

	scale10h = create_horizontal_scale(value, TRUE, TRUE, position);

	scale11h = create_horizontal_scale(value, TRUE, TRUE, position);
	update_marks(GTK_SCALE(scale11h), FALSE, GTK_POS_BOTTOM);

	scale12h = create_horizontal_scale(value, TRUE, TRUE, position);
	update_marks(GTK_SCALE(scale12h), TRUE, GTK_POS_BOTTOM);

	// layout
	add_to(hbox, vbox1, TRUE, TRUE, 5, 5);
		add_to(vbox1, scale1h, FALSE, FALSE, 5, 5);
		add_to(vbox1, scale2h, FALSE, FALSE, 5, 5);
		add_to(vbox1, scale3h, FALSE, FALSE, 5, 5);
		add_to(vbox1, scale4h, FALSE, FALSE, 5, 5);
		add_to(vbox1, scale5h, FALSE, FALSE, 5, 5);
		add_to(vbox1, scale6h, FALSE, FALSE, 5, 5);
	add_to(hbox, vbox2, TRUE, TRUE, 5, 5);
		add_to(vbox2, hboxa, TRUE, TRUE, 0, 0);
			add_to(hboxa, scale1v, FALSE, FALSE, 5, 5);
			add_to(hboxa, scale2v, FALSE, FALSE, 5, 5);
			add_to(hboxa, scale3v, FALSE, FALSE, 5, 5);
			add_to(hboxa, scale7v, FALSE, FALSE, 5, 5);
			add_to(hboxa, scale8v, FALSE, FALSE, 5, 5);
			add_to(hboxa, scale9v, FALSE, FALSE, 5, 5);
		add_to(vbox2, hboxb, TRUE, TRUE, 0, 0);
			add_to(hboxb, scale4v, FALSE, FALSE, 5, 5);
			add_to(hboxb, scale5v, FALSE, FALSE, 5, 5);
			add_to(hboxb, scale6v, FALSE, FALSE, 5, 5);
			add_to(hboxb, scale10v, FALSE, FALSE, 5, 5);
			add_to(hboxb, scale11v, FALSE, FALSE, 5, 5);
			add_to(hboxb, scale12v, FALSE, FALSE, 5, 5);
	add_to(hbox, vbox3, TRUE, TRUE, 5, 5);
		add_to(vbox3, scale7h, FALSE, FALSE, 5, 5);
		add_to(vbox3, scale8h, FALSE, FALSE, 5, 5);
		add_to(vbox3, scale9h, FALSE, FALSE, 5, 5);
		add_to(vbox3, scale10h, FALSE, FALSE, 5, 5);
		add_to(vbox3, scale11h, FALSE, FALSE, 5, 5);
		add_to(vbox3, scale12h, FALSE, FALSE, 5, 5);

	create_notebook_tab(notebook, text, hbox, FALSE);
}

static GtkWidget* create_horizontal_scale(gdouble value, gboolean draw, gboolean inverted, int position) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_horizontal_scale()\n");

	GtkWidget *scale;

	scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
	gtk_range_set_value(GTK_RANGE(scale), value);
	gtk_scale_set_draw_value(GTK_SCALE(scale), draw);
	gtk_scale_set_value_pos(GTK_SCALE(scale), position);
	gtk_range_set_inverted(GTK_RANGE(scale), inverted);
	gtk_widget_set_size_request(scale, 186, -1); // The 186

	return scale;
}

static GtkWidget* create_vertical_scale(gdouble value, gboolean draw, gboolean inverted, int position) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_vertical_scale()\n");

	GtkWidget *scale;

	scale = gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL, 0, 100, 1);
	gtk_scale_set_value_pos(GTK_SCALE(scale), position);
	gtk_range_set_inverted(GTK_RANGE(scale), inverted);
	gtk_scale_set_draw_value(GTK_SCALE(scale), draw);
	gtk_range_set_value(GTK_RANGE(scale), value);
	gtk_widget_set_size_request(scale, -1, 100); // The 100

	return scale;
}


// traditional menu

static void create_traditional_menubar(GtkApplication *app, GMenu *root) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_traditional_menubar()\n");

	GMenu *menu, *submenu, *section;
	GSimpleAction *action;

	// options
	menu = g_menu_new();
	g_menu_append_submenu(root, _app("_Options"), G_MENU_MODEL(menu));

		create_menuitem(app, menu, _gtk("_Open"), FALSE, AWF_ACCEL_OPEN, AWF_OPEN, "gtk-open", dialog_open);
		create_menuitem(app, menu, _app("Open recent file"), TRUE, AWF_ACCEL_RECE, AWF_RECE, NULL, NULL);
		create_menuitem(app, menu, _gtk("_Save"), FALSE, AWF_ACCEL_SAVE, AWF_SAVE, "gtk-save", dialog_save);
		create_menuitem(app, menu, _app("_Refresh"), FALSE, AWF_ACCEL_REFR, AWF_REFR, "gtk-refresh", G_CALLBACK(on_sighup)); // (update_theme)
		create_menuitem(app, menu, _app("Calendar"), FALSE, AWF_ACCEL_CALE, AWF_CALE, NULL, dialog_calendar);
		create_menuitem(app, menu, "Scales", FALSE, AWF_ACCEL_SCAL, AWF_SCAL, NULL, dialog_scales);
		create_menuitem(app, menu, _gtk("Properties"), FALSE, AWF_ACCEL_PROP, AWF_PROP, "gtk-properties", dialog_message);
		create_menuitem(app, menu, _gtk("Page Setup"), FALSE, AWF_ACCEL_PRSE, AWF_PRSE, NULL, dialog_page_setup); // gtk-page-setup removed
		create_menuitem(app, menu, _gtk("_Print"), FALSE, AWF_ACCEL_PRIN, AWF_PRIN, "gtk-print", dialog_print);

		submenu = g_menu_new();
		g_menu_append_submenu(menu, _app("More..."), G_MENU_MODEL(submenu));

			create_menuitem(app, submenu, _gtk("Cu_t"), FALSE, AWF_ACCEL_MCUT, AWF_MCUT, "gtk-cut", NULL);
			create_menuitem(app, submenu, _gtk("_Copy"), FALSE, AWF_ACCEL_MCOP, AWF_MCOP, "gtk-copy", NULL);
			create_menuitem(app, submenu, _gtk("_Paste"), FALSE, AWF_ACCEL_MPAS, AWF_MPAS, "gtk-paste", NULL);

		g_object_unref(submenu);

		submenu = g_menu_new();
		//g_menu_append_submenu(menu, _app("Less..."), G_MENU_MODEL(submenu));
		GMenuItem *less = g_menu_item_new_submenu(_app("Less..."), G_MENU_MODEL(submenu));
		g_menu_item_set_attribute(less, "submenu-action", "s", "disabled");
		g_menu_item_set_detailed_action(less, "disabled");
		g_menu_append_item(menu, less);
		g_object_unref(less);
		g_object_unref(submenu);

		section = g_menu_new();
		g_menu_append_section(menu, NULL, G_MENU_MODEL(section));

			action = g_simple_action_new_stateful("set-check-grp11", NULL, g_variant_new_boolean(FALSE));
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);
			create_menuitem_radio(section, g_strdup_printf("Check 1 %s", _app("(unchecked)")), TRUE, "app.set-check-grp11", FALSE);

			action = g_simple_action_new_stateful("set-check-grp12", NULL, g_variant_new_boolean(TRUE));
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);
			create_menuitem_radio(section, g_strdup_printf("Check 2 %s", _app("(checked)")), TRUE, "app.set-check-grp12", FALSE);

			create_menuitem_radio(section, g_strdup_printf("Check 3 %s", _app("(inconsistent)")), TRUE, NULL, FALSE); // @todo

			action = g_simple_action_new_stateful("set-check-grp21", NULL, g_variant_new_boolean(FALSE));
			g_simple_action_set_enabled(action, FALSE);
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);
			create_menuitem_radio(section, g_strdup_printf("Check 1 %s", _app("(unchecked)")), TRUE, "app.set-check-grp21", FALSE);

			action = g_simple_action_new_stateful("set-check-grp22", NULL, g_variant_new_boolean(TRUE));
			g_simple_action_set_enabled(action, FALSE);
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);
			create_menuitem_radio(section, g_strdup_printf("Check 2 %s", _app("(checked)")), TRUE, "app.set-check-grp22", FALSE);

			create_menuitem_radio(section, g_strdup_printf("Check 3 %s", _app("(inconsistent)")), TRUE, "set-check-grp23", FALSE); // @todo

		g_object_unref(section);

		section = g_menu_new();
		g_menu_append_section(menu, NULL, G_MENU_MODEL(section));

			action = g_simple_action_new_stateful("set-radio-grp1", G_VARIANT_TYPE_STRING, g_variant_new_string("checked"));
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);

			create_menuitem_radio(section, g_strdup_printf("Radio 1 %s", _app("(unchecked)")), TRUE, "app.set-radio-grp1::unchecked", FALSE);
			create_menuitem_radio(section, g_strdup_printf("Radio 2 %s", _app("(checked)")), TRUE, "app.set-radio-grp1::checked", FALSE);
			create_menuitem_radio(section, g_strdup_printf("Radio 3 %s", _app("(inconsistent)")), TRUE, NULL, FALSE); // @todo

			action = g_simple_action_new_stateful("set-radio-grp2", G_VARIANT_TYPE_STRING, g_variant_new_string("checked"));
			g_simple_action_set_enabled(action, FALSE);
			g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
			g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
			g_object_unref(action);

			create_menuitem_radio(section, g_strdup_printf("Radio 1 %s", _app("(unchecked)")), TRUE, "app.set-radio-grp2::unchecked", FALSE);
			create_menuitem_radio(section, g_strdup_printf("Radio 2 %s", _app("(checked)")), TRUE, "app.set-radio-grp2::checked", FALSE);
			create_menuitem_radio(section, g_strdup_printf("Radio 3 %s", _app("(inconsistent)")), TRUE, "disabled", FALSE); // @todo

		g_object_unref(section);

		section = g_menu_new();
		g_menu_append_section(menu, NULL, G_MENU_MODEL(section));

			create_menuitem(app, section, _gtk("_Close"), TRUE, AWF_ACCEL_CLOS, AWF_CLOS, "gtk-close", NULL);
			create_menuitem(app, section, _app("_Quit"), FALSE, AWF_ACCEL_QUIT, AWF_QUIT, "gtk-quit", quit);

		g_object_unref(section);

	g_object_unref(menu);

	// themes
	action = g_simple_action_new_stateful("set-theme", G_VARIANT_TYPE_STRING, g_variant_new_string(current_theme));
	g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
	g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
	g_object_unref(action);

	// system themes
	menu = g_menu_new();
	g_menu_append_submenu(root, _app("_System themes"), G_MENU_MODEL(menu));
	create_menu_themes(menu, list_system_theme, TRUE);
	g_object_unref(menu);

	// user themes
	menu = g_menu_new();
	g_menu_append_submenu(root, _app("_User themes"), G_MENU_MODEL(menu));
	create_menu_themes(menu, list_user_theme, FALSE);
	g_object_unref(menu);

	// application text direction
	action = g_simple_action_new_stateful("set-direction", G_VARIANT_TYPE_STRING, g_variant_new_string((current_direction == 1) ? "1" : "2"));
	g_signal_connect(action, "activate", G_CALLBACK(activate_action), NULL);
	g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));
	g_object_unref(action);

	menu = g_menu_new();
	g_menu_append_submenu(root, _app("_Text direction"), G_MENU_MODEL(menu));
		create_menuitem_radio(menu, _app("Left to Right (LTR)"), FALSE, g_strdup_printf("app.set-direction::%d", GTK_TEXT_DIR_LTR), TRUE);
		create_menuitem_radio(menu, _app("Right to Left (RTL)"), FALSE, g_strdup_printf("app.set-direction::%d", GTK_TEXT_DIR_RTL), TRUE);

	g_object_unref(menu);

	// help
	menu = g_menu_new();
	g_menu_append_submenu(root, _app("_Help"), G_MENU_MODEL(menu));

		create_menuitem(app, menu, "GtkInspector", FALSE, AWF_ACCEL_INSP, AWF_INSP, NULL, dialog_inspector);
		create_menuitem(app, menu, _gtk("About"), FALSE, AWF_ACCEL_ABOU, AWF_ABOU, "gtk-about", dialog_about);

	g_object_unref(menu);
}

// system themes or user themes

static void create_menu_themes(GMenu *menu, GList *list, gboolean system) {

	GMenu *submenu, *base;
	GList *iterator, *look;
	GString *label;
	gboolean mini;
	int total, count;

	total = g_list_length(list);
	mini  = total > 15;
	for (iterator = list; iterator; ) {

		// count how many following contiguous elements have iterator->data as prefix
		// avoids having a fixed list of themes
		count = 1;
		if (mini) {
			look = iterator->next;
			while (look && g_str_has_prefix((gchar*) look->data, (gchar*) iterator->data)) {
				count++;
				look = look->next;
			}
		}

		// main menu or sub menu
		if (mini && (count > 2) && (count != total)) {
			submenu = g_menu_new();

			label = g_string_new(iterator->data);
			g_string_replace(label, "_", "__", 0);
			g_menu_append_submenu(menu, label->str, G_MENU_MODEL(submenu)); //g_menu_append_submenu(menu, iterator->data, G_MENU_MODEL(submenu));
			g_string_free(label, TRUE);

			g_object_unref(submenu); // @todo use-after-unref
			base = submenu;
		}
		else {
			base = menu;
		}

		// create the menuitems for all themes in the group (or the single theme if count == 1)
		while (count--) {

			// system theme also available as user theme
			if (system && g_hash_table_lookup(hash_user_theme, iterator->data))
				create_menuitem_radio(base, iterator->data, FALSE, "disabled", FALSE); // @todo
			else
				create_menuitem_radio(base, iterator->data, FALSE, g_strdup_printf("app.set-theme::%s", (gchar*) iterator->data), TRUE);

			iterator = iterator->next;
		}
	}

	if (!list)
		g_menu_append(menu, _app("No themes found"), "disabled"); // @todo
}

static void create_menuitem_radio(GMenu *menu, gchar *text, gboolean free1, gchar *group, gboolean free2) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_menuitem_radio(%s)\n", text);

	GString *value = g_string_new(text);
	g_string_replace(value, "_", "__", 0);

	GMenuItem *menuitem = g_menu_item_new(value->str, group); // text
	g_menu_append_item(menu, menuitem);
	g_object_unref(menuitem);
	g_string_free(value, TRUE);

	if (free1)
		g_free(text);
	if (free2)
		g_free(group);
}

static void create_menuitem(GtkApplication *app, GMenu *menu, gchar *text, gboolean dsb, gchar *acl, gchar *kmp, gchar *icon, GCallback function) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m create_menuitem(%s)\n", text);

	GMenuItem *menuitem;
	GSimpleAction *action = NULL;
	gchar *full = "disabled";

	if (!dsb) {
		full = g_strdup_printf("app.%s", kmp);
		action = g_simple_action_new(kmp, NULL);
		g_action_map_add_action(G_ACTION_MAP(app), G_ACTION(action));

		const char *acckey[2] = { acl, NULL };
		gtk_application_set_accels_for_action(app, full, acckey);

		// for accels_change
		GString *label = g_string_new(text);
		g_string_replace(label, "_", "", 0);
		g_object_set_data(G_OBJECT(app), label->str, kmp);
		g_string_free(label, TRUE);
	}

	menuitem = g_menu_item_new(text, full);

	if (action && function)
		g_signal_connect(action, "activate", function, NULL);
	if (icon)
		g_menu_item_set_attribute_value(menuitem, "icon", g_variant_new_string(icon)); // with gtk4-classic, without the icon is hidden

	g_menu_append_item(menu, menuitem);
	g_object_unref(menuitem);

	if (!dsb) {
		g_object_unref(action);
		g_free(full);
	}
}

static void activate_action(GSimpleAction *action, GVariant *parameter, gpointer data) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m activate_action()\n");

	// radio
	if (parameter) {
		g_simple_action_set_state(action, parameter);
		if (strcmp(g_action_get_name(G_ACTION(action)), "set-theme") == 0)
			update_theme((gchar*) g_variant_get_string(parameter, NULL));
		else if (strcmp(g_action_get_name(G_ACTION(action)), "set-direction") == 0)
			update_text_direction((strcmp(g_variant_get_string(parameter, NULL), "1") == 0) ? 1 : 2);
	}
	// checkbox
	else {
		GVariant *actionState = g_action_get_state(G_ACTION(action));
		if (g_variant_get_boolean(actionState) == FALSE)
			g_simple_action_set_state(action, g_variant_new_boolean(TRUE));
		else
			g_simple_action_set_state(action, g_variant_new_boolean(FALSE));
		g_variant_unref(actionState);
	}
}

static void accels_load(GtkApplication *app) {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m accels_load()\n");

	gchar *path = g_build_filename(g_get_home_dir(), ".awf-accels", NULL);
	gchar *oldPath = g_build_filename(g_get_home_dir(), ".awf-gtk-accels", NULL);
	if (g_file_test(oldPath, G_FILE_TEST_EXISTS) && !g_file_test(path, G_FILE_TEST_EXISTS))
		g_rename(oldPath, path);
	g_free(oldPath);

	// gtk-can-change-accels for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	if (g_file_test(path, G_FILE_TEST_IS_REGULAR)) {

		gsize len = 0;
		gchar *content = NULL;

		if (g_file_get_contents(path, &content, &len, NULL)) {

			GActionMap *map = G_ACTION_MAP(app);
			gchar **lines = g_strsplit(content, "\n", -1);

			for (int idx = 0; lines[idx] != NULL; idx++) {

				//; (gtk_accel_path "<AWF>/Test/Print" "<Primary>p")
				gchar *l = g_strstrip(lines[idx]);
				if (l[0] == '\0' || l[0] == ';')
					continue;

				gchar *a = strchr(l, '"');
				if (!a)
					continue;

				gchar *b = strchr(a + 1, '"');
				if (!b)
					continue;

				gchar *c = strchr(b + 1, '"');
				if (!c)
					continue;

				gchar *d = strchr(c + 1, '"');
				if (!d)
					continue;

				gchar *kmp = g_strndup(a + 1, b - a - 1);
				gchar *acl = g_strndup(c + 1, d - c - 1);

				// find action by name (from <AWF>/Test/Open to app.Test.Open)
				if (g_str_has_prefix(kmp, "<AWF>/")) {

					if (awf_debug)
						g_printf("\033[33m[debug]\033[00m accels_foundInFile: %s %s\n", kmp, acl);

					gchar *full = g_strdelimit(g_strdup_printf("app.%s", kmp + 6), "/", '.');
					GAction *action = g_action_map_lookup_action(map, full + 4);
					if (action != NULL) {

						if (awf_debug)
							g_printf("\033[33m[debug]\033[00m accels_foundInMenu: %s %s %s\n", kmp, full, acl);

						const char *acckey[2] = { acl, NULL };
						gtk_application_set_accels_for_action(app, full, acckey);
						g_object_set_data(G_OBJECT(action), "shortcutModified", GINT_TO_POINTER(TRUE));
					}

					g_free(full);
				}

				g_free(kmp);
				g_free(acl);
			}

			g_strfreev(lines);
			g_free(content);
		}
	}

	g_free(path);
}

static gboolean accels_keypad(GtkEventControllerKey *controller, guint keyval, guint keycode, GdkModifierType state, gpointer data) {

	// gtk-can-change-accels for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	// shortcuts use 0-9 to display Ctrl+1 and not Ctrl+KP 1, but keypad sends KP_0..KP_9, so activate them manually
	gboolean found = FALSE;
	if ((keyval >= GDK_KEY_KP_0) && (keyval <= GDK_KEY_KP_9)) {

		GtkApplication *app = GTK_APPLICATION(g_application_get_default());
		gchar **names = g_action_group_list_actions(G_ACTION_GROUP(app));
		gchar *acl = gtk_accelerator_name(keyval - GDK_KEY_KP_0 + GDK_KEY_0, state & gtk_accelerator_get_default_mod_mask());

		for (int idx = 0; !found && (names[idx] != NULL); idx++) {
			gchar *full = g_strdup_printf("app.%s", names[idx]);
			gchar **accels = gtk_application_get_accels_for_action(app, full);
			if (g_strcmp0(accels[0], acl) == 0) {
				g_action_group_activate_action(G_ACTION_GROUP(app), names[idx], NULL);
				found = TRUE;
			}
			g_strfreev(accels);
			g_free(full);
		}

		g_strfreev(names);
		g_free(acl);
	}

	return found;
}

static gboolean accels_change(GtkEventControllerKey *controller, guint keyval, guint keycode, GdkModifierType state, gpointer data) {

	// gtk-can-change-accels for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	// identify menuitem and keys pressed
	GtkApplication *app = GTK_APPLICATION(g_application_get_default());
	GActionMap *map = G_ACTION_MAP(app);

	// menuitem of the menubar selected, it's a GtkModelButton without action name
	GtkWidget *menuitem = gtk_root_get_focus(GTK_ROOT(window));
	if (!menuitem || !gtk_widget_get_ancestor(menuitem, GTK_TYPE_POPOVER_MENU_BAR) || !g_object_class_find_property(G_OBJECT_GET_CLASS(menuitem), "text"))
		return FALSE;
	if (gdk_key_event_is_modifier(gtk_event_controller_get_current_event(GTK_EVENT_CONTROLLER(controller))))
		return FALSE;

	// from text (Open)
	gchar *label = NULL;
	g_object_get(menuitem, "text", &label, NULL);
	if (!label)
		return FALSE;

	// to kmp (Test.Open)
	gchar *kmp = g_object_get_data(G_OBJECT(app), label);
	if (!kmp) {
		g_free(label);
		return FALSE;
	}

	// to action
	GAction *action = g_action_map_lookup_action(map, kmp);
	if (!action) {
		g_free(label);
		return FALSE;
	}

	state &= gtk_accelerator_get_default_mod_mask();
	keyval = gdk_keyval_to_lower(keyval);

	// 0-9 only from keypad
	gboolean digit = (keyval >= GDK_KEY_0) && (keyval <= GDK_KEY_9);
	if ((keyval >= GDK_KEY_KP_0) && (keyval <= GDK_KEY_KP_9))
		keyval = keyval - GDK_KEY_KP_0 + GDK_KEY_0;

	gchar *acl = gtk_accelerator_name(keyval, state);
	gboolean del = (keyval == GDK_KEY_Delete) || (keyval == GDK_KEY_KP_Delete) || (keyval == GDK_KEY_BackSpace);

	// debug
	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m accels_change(%s, %s, %s)*\n", label, kmp, acl);

	g_free(label);

	// remove existing keyboard shortcut and set new keyboard shortcut, the menu stays open
	// a shortcut already used by another item is removed from it
	if (!digit && !(state & GDK_ALT_MASK) && (
		del ||
		// f1..12
		((keyval >= GDK_KEY_F1) && (keyval <= GDK_KEY_F12)) ||
		// ctrl/shift/super + 0-9/return
		(state && (((keyval >= GDK_KEY_0) && (keyval <= GDK_KEY_9)) || (keyval == GDK_KEY_Return))) ||
		// ctrl/super + a..z (not shift, otherwise the shortcut is activated instead of typing the letter in a text field)
		((state & (GDK_CONTROL_MASK | GDK_SUPER_MASK)) && (keyval >= GDK_KEY_a) && (keyval <= GDK_KEY_z))
	)) {
		must_save_accels = TRUE;
		if (del)
			g_clear_pointer(&acl, g_free);

		gchar **names = g_action_group_list_actions(G_ACTION_GROUP(app));
		for (int idx = 0; names[idx] != NULL; idx++) {
			gchar *full = g_strdup_printf("app.%s", names[idx]);
			gchar **accels = gtk_application_get_accels_for_action(app, full);
			GAction *other = g_action_map_lookup_action(map, names[idx]);
			if ((other == action) || (acl && (g_strcmp0(accels[0], acl) == 0))) {
				// "" and not NULL, otherwise the old shortcut stays displayed in the menu
				const char *acckey[2] = { ((other == action) && acl) ? acl : "", NULL };
				gtk_application_set_accels_for_action(app, full, acckey);
				g_object_set_data(G_OBJECT(other), "shortcutModified", GINT_TO_POINTER(TRUE));
			}
			g_strfreev(accels);
			g_free(full);
		}

		if (awf_debug)
			g_printf("\033[33m[debug]\033[00m new_shortcut: %s\n", del ? "none" : acl);

		g_strfreev(names);
		g_free(acl);
		return TRUE;
	}

	g_free(acl);

	// refused combination is consumed (return true), nothing happens and the menu stays open
	return (state & (GDK_CONTROL_MASK | GDK_ALT_MASK | GDK_SUPER_MASK)) != 0;
}

static void accels_attach(GtkWidget *widget) {

	// the menus of the menubar are popovers, so the window does not receive the keyboard events
	// a breakpoint can set the same menu model again, so the popovers already done are skipped
	if (GTK_IS_POPOVER_MENU(widget) && gtk_widget_get_ancestor(widget, GTK_TYPE_POPOVER_MENU_BAR) && !g_object_get_data(G_OBJECT(widget), "awf")) {

		// GtkLabel is before GtkPopoverMenu
		if (awf_trace)
			g_printf("\033[36m[trace]\033[00m accels_attach(%s)\n", gtk_label_get_label(GTK_LABEL(gtk_widget_get_prev_sibling(widget))));

		GtkEventController *event = gtk_event_controller_key_new();
		gtk_event_controller_set_propagation_phase(event, GTK_PHASE_CAPTURE);
		g_signal_connect(event, "key-pressed", G_CALLBACK(accels_change), NULL);
		gtk_widget_add_controller(widget, event);
		g_object_set_data(G_OBJECT(widget), "awf", GINT_TO_POINTER(TRUE));
	}

	for (GtkWidget *child = gtk_widget_get_first_child(widget); child; child = gtk_widget_get_next_sibling(child))
		accels_attach(child);
}

static void accels_dialog(GListModel *list, guint position, guint removed, guint added, gpointer app) {

	// dialogs do not receive the shortcuts of the window, so add the inspector shortcut to each new dialog
	gchar **accels = gtk_application_get_accels_for_action(app, "app." AWF_INSP);

	if (added && accels[0]) {
		GtkWidget *dialog = g_list_model_get_item(list, position);
		GtkEventController *event = gtk_shortcut_controller_new();
		gtk_shortcut_controller_add_shortcut(GTK_SHORTCUT_CONTROLLER(event),
			gtk_shortcut_new(gtk_shortcut_trigger_parse_string(accels[0]), gtk_named_action_new("app." AWF_INSP)));
		gtk_widget_insert_action_group(dialog, "app", app);
		gtk_widget_add_controller(dialog, event);
		g_object_unref(dialog);
	}

	g_strfreev(accels);
}

static void accels_save() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m accels_save()\n");

	// gtk-can-change-accels for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	if (must_save_accels) {

		GtkApplication *app = GTK_APPLICATION(g_application_get_default());
		gchar **names    = g_action_group_list_actions(G_ACTION_GROUP(app));
		GString *content = g_string_new("; ");
		gboolean modified;

		g_string_append(content, g_get_prgname());
		g_string_append(content, " GtkAccelMap rc-file         -*- scheme -*-\n");
		g_string_append(content, "; this file is an automated accelerator map dump\n");
		g_string_append(content, ";\n");

		for (int idx = 0; names[idx] != NULL; idx++) {
			if (g_str_has_prefix(names[idx], "Test.")) {

				gchar *full    = g_strdup_printf("app.%s", names[idx]);
				gchar **accels = gtk_application_get_accels_for_action(app, full);
				GString *acl   = g_string_new(accels[0] ? accels[0] : "");
				g_string_replace(acl, "<Control>", "<Primary>", 0);

				modified = g_object_get_data(G_OBJECT(g_action_map_lookup_action(G_ACTION_MAP(app), names[idx])), "shortcutModified") != NULL;
				g_string_append_printf(content, "%s(gtk_accel_path \"<AWF>/%s\" \"%s\")\n", modified ? "" : "; ", g_strdelimit(names[idx], ".", '/'), acl->str);
				g_string_free(acl, TRUE);
				g_strfreev(accels);
				g_free(full);
			}
		}

		gchar *path = g_build_filename(g_get_home_dir(), ".awf-accels", NULL);
		if (!g_file_test(path, G_FILE_TEST_IS_SYMLINK))
			g_file_set_contents(path, content->str, -1, NULL);
		g_string_free(content, TRUE);
		g_strfreev(names);
		g_free(path);
	}
}


// dialogs

static void dialog_open() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_open()\n");

	#if GTK_CHECK_VERSION (4,10,0)
		GtkFileDialog *dialog = gtk_file_dialog_new();

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "GtkFileDialog:Open", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		gtk_file_dialog_set_title(dialog, text);
		g_free(text);

		GFile *home = g_file_new_for_path(g_get_home_dir());
		gtk_file_dialog_set_initial_folder(dialog, home);
		g_object_unref(home);

		gtk_file_dialog_open_multiple(dialog, GTK_WINDOW(window), NULL, NULL, NULL);
		g_object_unref(dialog);
	#else
		GtkWidget *dialog = gtk_file_chooser_dialog_new(
			"GtkFileChooserDialog:Open",
			GTK_WINDOW(window),
			GTK_FILE_CHOOSER_ACTION_OPEN,
			_gtk("_Cancel"),
			GTK_RESPONSE_CANCEL,
			_gtk("_Open"),
			GTK_RESPONSE_ACCEPT,
			NULL);

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "GtkFileChooserDialog:Open", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		gtk_window_set_title(GTK_WINDOW(dialog), text);
		g_free(text);

		GFile *home = g_file_new_for_path(g_get_home_dir());
		gtk_file_chooser_set_current_folder(GTK_FILE_CHOOSER(dialog), home, NULL);
		g_object_unref(home);

		gtk_file_chooser_set_select_multiple(GTK_FILE_CHOOSER(dialog), TRUE);
		g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
		gtk_window_present(GTK_WINDOW(dialog));
	#endif
}

static void dialog_save() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_save()\n");

	#if GTK_CHECK_VERSION (4,10,0)
		GtkFileDialog *dialog = gtk_file_dialog_new();

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "GtkFileDialog:Save", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		gtk_file_dialog_set_title(dialog, text);
		g_free(text);

		GFile *home = g_file_new_for_path(g_get_home_dir());
		gtk_file_dialog_set_initial_folder(dialog, home);
		g_object_unref(home);

		gtk_file_dialog_save(dialog, GTK_WINDOW(window), NULL, NULL, NULL);
		g_object_unref(dialog);
	#else
		GtkWidget *dialog = gtk_file_chooser_dialog_new(
			"GtkFileChooserDialog:Save",
			GTK_WINDOW(window),
			GTK_FILE_CHOOSER_ACTION_SAVE,
			_gtk("_Cancel"),
			GTK_RESPONSE_CANCEL,
			_gtk("_Save"),
			GTK_RESPONSE_ACCEPT,
			NULL);

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "GtkFileChooserDialog:Save", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		gtk_window_set_title(GTK_WINDOW(dialog), text);
		g_free(text);

		GFile *home = g_file_new_for_path(g_get_home_dir());
		gtk_file_chooser_set_current_folder(GTK_FILE_CHOOSER(dialog), home, NULL);
		g_object_unref(home);

		g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
		gtk_window_present(GTK_WINDOW(dialog));
	#endif
}

static void dialog_message() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_message()\n");

	#if ADW_CHECK_VERSION (1,5,0)
		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "AdwAlertDialog", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);

		AdwDialog *dialog = adw_alert_dialog_new(text, _app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."));
		adw_alert_dialog_add_responses(ADW_ALERT_DIALOG(dialog), "no", _gtk("_No"), "yes", _gtk("_Yes"), NULL);
		adw_alert_dialog_set_default_response(ADW_ALERT_DIALOG(dialog), "yes");
		adw_alert_dialog_set_close_response(ADW_ALERT_DIALOG(dialog), "no");

		adw_dialog_present(dialog, window);
		g_free(text);
	#else
		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "AdwMessageDialog", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);

		GtkWidget *dialog = adw_message_dialog_new(GTK_WINDOW(window), text, _app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."));
		adw_message_dialog_add_responses(ADW_MESSAGE_DIALOG(dialog), "no", _gtk("_No"), "yes", _gtk("_Yes"), NULL);
		adw_message_dialog_set_default_response(ADW_MESSAGE_DIALOG(dialog), "yes");
		adw_message_dialog_set_close_response(ADW_MESSAGE_DIALOG(dialog), "no");

		gtk_window_present(GTK_WINDOW(dialog));
		g_free(text);
	#endif
}

static void dialog_page_setup() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_page_setup()\n");

	GtkPageSetup *setup = gtk_print_run_page_setup_dialog(GTK_WINDOW(window), NULL, NULL);
	g_object_unref(setup);
}

static void dialog_print() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_print()\n");

	GtkPrintOperation *op = gtk_print_operation_new();
	gtk_print_operation_run(op, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW(window), NULL);
	g_object_unref(op);
}

static void dialog_about() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_about()\n");

	//GdkPaintable *logo = NULL;
	#if defined (G_OS_WIN32)
		HICON hIcon = (HICON) LoadImage(GetModuleHandle(NULL), "IDI_ICON1", IMAGE_ICON, 64, 64, LR_DEFAULTSIZE);
		//if (hIcon) @todo logo
		//	logo = GDK_PAINTABLE(hicon_to_texture(hIcon));
	#endif

	gchar *classic = "";
	if (g_object_class_find_property(G_OBJECT_GET_CLASS(gtk_settings_get_default()), "gtk4-classic") != NULL)
		classic = "\ngtk4-classic";

	gchar *t1, *t2, *t3;
	#if ADW_CHECK_VERSION (1,5,0)
	adw_show_about_dialog(window,
	#else
	adw_show_about_window(GTK_WINDOW(window),
	#endif
		"application-name", "awf-adw",
		"application-icon", GETTEXT_PACKAGE, // @todo logo
		"version", VERSION,
		"comments", t1 = g_strdup_printf("%s\n\n%s\n%s\n\n%s%s",
			_app("A widget factory is a theme preview application for GTK and Qt. It displays the various widget types in a single window allowing to see the visual effect of the applied theme."),
			t2 = g_strdup_printf(_app("Remove %s file"), "~/.awf-accels"),
			_app("to reset keyboard shortcuts."),
			t3 = get_versions(),
			classic
		),
		"website", "https://github.com/luigifab/awf-extended",
		"copyright", "Copyright © 2020-2027 Fabrice Creuzot (luigifab)\nCopyright © 2011-2017 Valère Monseur (valr)",
		"developer-name", "Fabrice Creuzot (luigifab)",
		"license", _app("A widget factory is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the free software foundation, either version 3 of the license, or (at your option) any later version."),
		"developers", (const char *[]){
			"Fabrice Creuzot (luigifab)",
			"Valère Monseur (valr) / original software",
			NULL,
		},
		"translator-credits", _app("translator-credits"),
		NULL);

	g_free(t1);
	g_free(t2);
	g_free(t3);

	#if defined (G_OS_WIN32)
		if (hIcon) {
			//if (logo)
			//	g_object_unref(logo);
			DestroyIcon(hIcon);
		}
	#endif
}

static void dialog_inspector() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_inspector()\n");

	gtk_window_set_interactive_debugging(TRUE);

	GListModel *list = gtk_window_get_toplevels();
	for (guint idx = 0; idx < g_list_model_get_n_items(list); idx++) {
		GtkWidget *widget = g_list_model_get_item(list, idx);
		if (strcmp(G_OBJECT_TYPE_NAME(widget), "GtkInspectorWindow") == 0)
			gtk_window_set_default_size(GTK_WINDOW(widget), 600, 400);
		g_object_unref(widget);
	}
}

static void dialog_calendar() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_calendar()\n");

	GtkWidget *infobar, *calendar, *vbox = BOXV;

	// info bars and calendar
	#if ADW_CHECK_VERSION (1,3,0)
		infobar = adw_banner_new(_app("This is an info bar."));
		adw_banner_set_button_label(ADW_BANNER(infobar), _gtk("_OK"));
		adw_banner_set_revealed(ADW_BANNER(infobar), TRUE);
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = adw_banner_new(_app("This is a question bar."));
		adw_banner_set_button_label(ADW_BANNER(infobar), _app("Ok"));
		adw_banner_set_revealed(ADW_BANNER(infobar), TRUE);
		gtk_widget_add_css_class(infobar, "question");
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = adw_banner_new(_app("This is a warning bar."));
		adw_banner_set_revealed(ADW_BANNER(infobar), TRUE);
		gtk_widget_add_css_class(infobar, "warning");
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = adw_banner_new(_app("This is an error bar."));
		adw_banner_set_revealed(ADW_BANNER(infobar), TRUE);
		gtk_widget_add_css_class(infobar, "error");
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);
	#else
		infobar = gtk_info_bar_new_with_buttons(_gtk("_OK"), GTK_RESPONSE_OK, NULL);
		gtk_info_bar_set_message_type(GTK_INFO_BAR(infobar), GTK_MESSAGE_INFO);
		gtk_info_bar_add_child(GTK_INFO_BAR(infobar), gtk_label_new(_app("This is an info bar.")));
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = gtk_info_bar_new_with_buttons(_app("Ok"), GTK_RESPONSE_OK, NULL);
		gtk_info_bar_set_message_type(GTK_INFO_BAR(infobar), GTK_MESSAGE_QUESTION);
		gtk_info_bar_add_child(GTK_INFO_BAR(infobar), gtk_label_new(_app("This is a question bar.")));
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = gtk_info_bar_new();
		gtk_info_bar_set_message_type(GTK_INFO_BAR(infobar), GTK_MESSAGE_WARNING);
		gtk_info_bar_add_child(GTK_INFO_BAR(infobar), gtk_label_new(_app("This is a warning bar.")));
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);

		infobar = gtk_info_bar_new();
		gtk_info_bar_set_message_type(GTK_INFO_BAR(infobar), GTK_MESSAGE_ERROR);
		gtk_info_bar_add_child(GTK_INFO_BAR(infobar), gtk_label_new(_app("This is an error bar.")));
		add_to(vbox, infobar, FALSE, FALSE, 0, 0);
	#endif

	calendar = gtk_calendar_new();
	gtk_calendar_set_show_day_names(GTK_CALENDAR(calendar), TRUE);
	gtk_calendar_set_show_week_numbers(GTK_CALENDAR(calendar), TRUE);
	add_to(vbox, calendar, FALSE, FALSE, 0, 0);

	gtk_box_set_spacing(GTK_BOX(vbox), 5);
	show_dialog(vbox, 350);
}

static void dialog_scales() {

	if (awf_trace)
		g_printf("\033[36m[trace]\033[00m dialog_scales()\n");

	GtkWidget *notebook;

	// notebook and scales
	notebook = gtk_notebook_new();
	gtk_notebook_set_scrollable(GTK_NOTEBOOK(notebook), FALSE);
	gtk_notebook_set_tab_pos(GTK_NOTEBOOK(notebook), GTK_POS_TOP);
		create_scales(notebook, "value top", GTK_POS_TOP);
		create_scales(notebook, "value right", GTK_POS_RIGHT);
		create_scales(notebook, "value bottom", GTK_POS_BOTTOM);
		create_scales(notebook, "value left", GTK_POS_LEFT);

	show_dialog(notebook, -1);
}

static void show_dialog(GtkWidget *content, int width) {

	GtkWidget *toolbarview = adw_toolbar_view_new();
	adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(toolbarview), adw_header_bar_new());
	adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbarview), content);

	GtkWidget *btn = gtk_button_new_with_mnemonic(_gtk("_Close"));
	gtk_widget_set_halign(btn, GTK_ALIGN_END);
	adw_toolbar_view_add_bottom_bar(ADW_TOOLBAR_VIEW(toolbarview), btn);

	// AdwDialog or AdwWindow:Modal
	#if ADW_CHECK_VERSION (1,5,0)
		AdwDialog *dialog = adw_dialog_new();
		adw_dialog_set_child(dialog, toolbarview);
		g_signal_connect_swapped(btn, "clicked", G_CALLBACK(adw_dialog_close), dialog);

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "AdwDialog", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		adw_dialog_set_title(dialog, text);
		g_free(text);

		gtk_widget_set_name(GTK_WIDGET(dialog), "AwfDialogWindow");
		adw_dialog_set_content_width(dialog, width);
		adw_dialog_set_focus(dialog, btn);
		adw_dialog_present(dialog, window);
	#else
		GtkWidget *dialog = adw_window_new();
		adw_window_set_content(ADW_WINDOW(dialog), toolbarview);
		g_signal_connect_swapped(btn, "clicked", G_CALLBACK(gtk_window_destroy), dialog);

		gchar *text = g_strdup_printf("%s - GTK %d.%d Adwaita %d.%d", "AdwWindow:Modal", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, ADW_MAJOR_VERSION, ADW_MINOR_VERSION);
		gtk_window_set_title(GTK_WINDOW(dialog), text);
		g_free(text);

		gtk_window_set_modal(GTK_WINDOW(dialog), TRUE);
		gtk_window_set_transient_for(GTK_WINDOW(dialog), GTK_WINDOW(window));
		gtk_widget_set_name(dialog, "AwfDialogWindow");
		gtk_window_set_resizable(GTK_WINDOW(dialog), FALSE);
		gtk_widget_set_size_request(dialog, width, -1);
		gtk_widget_grab_focus(btn);
		gtk_window_present(GTK_WINDOW(dialog));
	#endif
}


// gtk-scroll-tabs for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
// @see https://github.com/mate-desktop/mate-control-center/blob/master/capplets/common/capplet-util.c
// for on_scrolltabs source function is capplet_dialog_page_scroll_event_cb
//  of mate-appearance-properties from mate-control-center, GNU GPL 2.0+

static gboolean on_scrolltabs(GtkEventControllerScroll *event, double dx, double dy, GtkWidget *widget) {

	// gtk-scroll-tabs for GTK 4.x | so same GTK 2.24 3.x 4.x & Qt 4.8 5.x 6.x
	GtkWidget *child, *eventWidget, *actionWidget;
	GtkNotebook *notebook;

	while (!GTK_IS_NOTEBOOK(widget))
		widget = gtk_widget_get_parent(widget);

	notebook = GTK_NOTEBOOK(widget);

	child = gtk_notebook_get_nth_page(notebook, gtk_notebook_get_current_page(notebook));
	if (child == NULL)
		return FALSE;

	// ignore scroll events from the content of the page
	eventWidget = gtk_event_controller_get_widget(GTK_EVENT_CONTROLLER(event));
	if (eventWidget == NULL || eventWidget == child || gtk_widget_is_ancestor(eventWidget, child))
		return FALSE;

	// and also from the action widgets
	actionWidget = gtk_notebook_get_action_widget(notebook, GTK_PACK_START);
	if (eventWidget == actionWidget || (actionWidget != NULL && gtk_widget_is_ancestor(eventWidget, actionWidget)))
		return FALSE;
	actionWidget = gtk_notebook_get_action_widget(notebook, GTK_PACK_END);
	if (eventWidget == actionWidget || (actionWidget != NULL && gtk_widget_is_ancestor(eventWidget, actionWidget)))
		return FALSE;

	if ((dy > 0) || (dx > 0))
		gtk_notebook_next_page(notebook);
	else if ((dy < 0) || (dx < 0))
		gtk_notebook_prev_page(notebook);

	return TRUE;
}

static gboolean on_scrolltoolbar(GtkEventControllerScroll *event, double dx, double dy, GtkWidget *widget) {

	GtkAdjustment *adj = gtk_scrolled_window_get_hadjustment(GTK_SCROLLED_WINDOW(widget));
	double step = (gtk_event_controller_scroll_get_unit(event) == GDK_SCROLL_UNIT_WHEEL) ? 50 : 1;
	gtk_adjustment_set_value(adj, gtk_adjustment_get_value(adj) + dy * step);

	return TRUE;
}


// yolo