#include "ui.h"
#include <stdio.h>

static void on_convert_clicked(GtkButton *button, gpointer user_data) {
    AppWidgets *widgets = (AppWidgets *)user_data;
    
    if (!widgets->data) {
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Ошибка: данные не загружены");
        return;
    }
    
    const char *amount_text = gtk_editable_get_text(GTK_EDITABLE(widgets->amount_entry));
    double amount = atof(amount_text);
    
    if (amount <= 0) {
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Введите корректную сумму");
        return;
    }
    
    GtkStringObject *from_obj = gtk_drop_down_get_selected_item(
        GTK_DROP_DOWN(widgets->from_dropdown));
    GtkStringObject *to_obj = gtk_drop_down_get_selected_item(
        GTK_DROP_DOWN(widgets->to_dropdown));
    
    if (!from_obj || !to_obj) {
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Выберите валюты");
        return;
    }
    
    const char *from = gtk_string_object_get_string(from_obj);
    const char *to = gtk_string_object_get_string(to_obj);
    
    double result = convert_currency(widgets->data, from, to, amount);
    
    if (result < 0) {
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Ошибка конвертации");
        return;
    }
    
    char result_text[256];
    snprintf(result_text, sizeof(result_text), 
             "Результат: %.2f", result);
    gtk_label_set_text(GTK_LABEL(widgets->result_label), result_text);
}

static void on_refresh_clicked(GtkButton *button, gpointer user_data) {
    AppWidgets *widgets = (AppWidgets *)user_data;
    
    if (widgets->data) {
        free_currency_data(widgets->data);
    }
    
    time_t now = time(NULL);
    struct tm *date = localtime(&now);
    
    widgets->data = fetch_currency_data(date);
    
    if (widgets->data) {
        GtkStringList *list = gtk_string_list_new(NULL);
        for (int i = 0; i < widgets->data->count; i++) {
            gtk_string_list_append(list, widgets->data->currencies[i].name);
        }
        
        gtk_drop_down_set_model(GTK_DROP_DOWN(widgets->from_dropdown), 
                               G_LIST_MODEL(list));
        gtk_drop_down_set_model(GTK_DROP_DOWN(widgets->to_dropdown), 
                               G_LIST_MODEL(list));
        
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Курсы обновлены");
    } else {
        gtk_label_set_text(GTK_LABEL(widgets->result_label), 
                          "Ошибка загрузки данных");
    }
}

void create_ui(AdwApplication *app, gpointer user_data) {
    AppWidgets *widgets = g_new0(AppWidgets, 1);
    widgets->app = app;
    
    widgets->window = ADW_APPLICATION_WINDOW(
        adw_application_window_new(GTK_APPLICATION(app)));
    gtk_window_set_title(GTK_WINDOW(widgets->window), "Конвертер валют");
    gtk_window_set_default_size(GTK_WINDOW(widgets->window), 400, 500);
    
    GtkWidget *header = adw_header_bar_new();
    
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_margin_top(main_box, 20);
    gtk_widget_set_margin_bottom(main_box, 20);
    gtk_widget_set_margin_start(main_box, 20);
    gtk_widget_set_margin_end(main_box, 20);

    GtkWidget *content_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    
    GtkWidget *from_label = gtk_label_new("Из валюты:");
    gtk_widget_set_halign(from_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(content_box), from_label);
    
    widgets->from_dropdown = gtk_drop_down_new(NULL, NULL);
    gtk_box_append(GTK_BOX(content_box), widgets->from_dropdown);
    
    GtkWidget *to_label = gtk_label_new("В валюту:");
    gtk_widget_set_halign(to_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(content_box), to_label);
    
    widgets->to_dropdown = gtk_drop_down_new(NULL, NULL);
    gtk_box_append(GTK_BOX(content_box), widgets->to_dropdown);
    
    GtkWidget *amount_label = gtk_label_new("Сумма:");
    gtk_widget_set_halign(amount_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(content_box), amount_label);
    
    widgets->amount_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(widgets->amount_entry), "Введите сумму");
    gtk_box_append(GTK_BOX(content_box), widgets->amount_entry);
    
    GtkWidget *convert_button = gtk_button_new_with_label("Конвертировать");
    gtk_widget_add_css_class(convert_button, "suggested-action");
    g_signal_connect(convert_button, "clicked", 
                    G_CALLBACK(on_convert_clicked), widgets);
    gtk_box_append(GTK_BOX(content_box), convert_button);
    
    widgets->result_label = gtk_label_new("Результат появится здесь");
    gtk_widget_set_margin_top(widgets->result_label, 20);
    gtk_box_append(GTK_BOX(content_box), widgets->result_label);
    
    widgets->refresh_button = gtk_button_new_with_label("Обновить курсы");
    gtk_widget_set_margin_top(widgets->refresh_button, 20);
    g_signal_connect(widgets->refresh_button, "clicked", 
                    G_CALLBACK(on_refresh_clicked), widgets);
    gtk_box_append(GTK_BOX(content_box), widgets->refresh_button);
    
    gtk_box_append(GTK_BOX(main_box), content_box);
    
    GtkWidget *toolbar_view = adw_toolbar_view_new();
    adw_toolbar_view_add_top_bar(ADW_TOOLBAR_VIEW(toolbar_view), header);
    adw_toolbar_view_set_content(ADW_TOOLBAR_VIEW(toolbar_view), main_box);
    
    adw_application_window_set_content(widgets->window, toolbar_view);
    
    on_refresh_clicked(NULL, widgets);
    
    gtk_window_present(GTK_WINDOW(widgets->window));
}
