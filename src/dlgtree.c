/* Dialog flags in the saved game and the dialog loop, SC3.EXE 0x56230-0x5632F: save_chunk_diag,
   load_chunk_diag, dialog_run_tree. */
extern unsigned char dialog_flags_nodes[], dialog_flags_lists[], dialog_flags_choices[];

void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
char choice_node_exists(unsigned short node);
char choice_is_selected(unsigned short list, unsigned short item);
void choice_flags_or(unsigned short list, unsigned short item, unsigned char bits);
void choice_node_run_callback(unsigned short node);
void choice_list_run_callback(unsigned short list, unsigned short item);
unsigned short choice_follow(unsigned short node, unsigned short item);
void dialog_say_line(unsigned short node);
unsigned short ui_choice_list_screen(unsigned short list);

void save_chunk_diag(void)
{
    save_write_raw(dialog_flags_nodes, 0xDAD);
    save_write_raw(dialog_flags_choices, 0xEDD);
    save_write_raw(dialog_flags_lists, 0x596);
}

void load_chunk_diag(void)
{
    load_read_raw(dialog_flags_nodes, 0xDAD);
    load_read_raw(dialog_flags_choices, 0xEDD);
    load_read_raw(dialog_flags_lists, 0x596);
}

void dialog_run_tree(unsigned short node)
{
    unsigned short item;

    while (node != 0xFFFF) {
        if (choice_node_exists(node)) {
            if (choice_is_selected(node, 0))
                dialog_say_line(node);
            choice_flags_or(node, 0, 2);
            choice_node_run_callback(node);
            node = choice_follow(node, 0);
        } else {
            item = ui_choice_list_screen(node);
            if (item == 0xFFFF)
                break;
            choice_flags_or(node, item, 2);
            choice_list_run_callback(node, item);
            node = choice_follow(node, item);
        }
    }
}
