#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

void show_menu();
void show_users();
void show_groups(const char* current_user);
void leave_chat();
void open_private_chat(const char* current_user, const char* target_user);

#endif
