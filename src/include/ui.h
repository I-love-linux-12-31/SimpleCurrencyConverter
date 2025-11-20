#ifndef UI_H
#define UI_H

#include <adwaita.h>
#include "api.h"

typedef struct {
    AdwApplication *app;
    AdwApplicationWindow *window;
    GtkWidget *from_dropdown;
    GtkWidget *to_dropdown;
    GtkWidget *amount_entry;
    GtkWidget *result_label;
    GtkWidget *refresh_button;
    CurrencyData *data;
} AppWidgets;

void create_ui(AdwApplication *app, gpointer user_data);

#endif
