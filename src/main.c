#include <adwaita.h>
#include "ui.h"
#include "api.h"

static void on_activate(GtkApplication *app, gpointer user_data) {
    create_ui(ADW_APPLICATION(app), user_data);
}

int main(int argc, char *argv[]) {
    AdwApplication *app = adw_application_new("org.YaroslavKuznetsov.SimpleCurrencyConverter", 
                                              G_APPLICATION_DEFAULT_FLAGS);
    
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    
    return status;
}
