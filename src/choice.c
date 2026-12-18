/* Dialog choices, SC3.EXE 0x55D80-0x55EDF: choice_kind, choice_node_get, choice_list_get,
   choice_item_get, choice_flags_ptr. */
#pragma pack(1)
struct dlg_node {           /* dialog_node_table, 8 bytes */
    short portrait;
    unsigned short text;    /* +0x02 */
    unsigned short next;    /* +0x04 */
    unsigned short call;    /* +0x06: dat_0d2f6c[call] */
};

struct dlg_list {           /* dialog_list_table, 5 bytes */
    unsigned char count;
    unsigned short first;   /* +0x01: in dialog_choice_table */
    unsigned short call;    /* +0x03: dat_0d7d88[call] */
};

struct dlg_choice {         /* dialog_choice_table, 4 bytes */
    unsigned short text;
    unsigned short next;    /* +0x02 */
};
#pragma pack()

extern struct dlg_node dialog_node_table[];
extern struct dlg_list dialog_list_table[];
extern struct dlg_choice dialog_choice_table[];
extern unsigned char *dialog_text_table[];
extern unsigned char dialog_flags_nodes[], dialog_flags_lists[], dialog_flags_choices[];
extern void (*dat_0d2f6c[])(unsigned short node);   /* [0]: the number of nodes */
extern void (*dat_0d7d88[])(unsigned short list, unsigned short item);
extern unsigned short dat_0da03a, dat_0cb454;       /* the numbers of lists and computed nodes */
extern unsigned short (*dat_0ca9e8[])(void);        /* computed nodes */
extern unsigned char *(*dat_0ca9c0[])(void);        /* computed texts */

unsigned char *text_get(unsigned char *id);
char choice_node_exists(unsigned short node);
char choice_list_exists(unsigned short list);
char choice_dyn_exists(unsigned short node);
struct dlg_list *choice_list_get(unsigned short list);
unsigned char *choice_text_lookup();
unsigned char *choice_get_text_id(unsigned short node);
short choice_kind(unsigned short n);

short choice_kind(unsigned short n)
{
    if (n < 0x8000)
        return 0;
    if (n < 0xC000)
        return 1;
    return 2;
}

struct dlg_node *choice_node_get(unsigned short node)
{
    if (choice_node_exists(node))
        return &dialog_node_table[node];
    return 0;
}

struct dlg_list *choice_list_get(unsigned short list)
{
    if (choice_list_exists(list))
        return &dialog_list_table[list - 0x8000];
    return 0;
}

struct dlg_choice *choice_item_get(unsigned short list, unsigned short item)
{
    struct dlg_list *l;

    if (choice_list_exists(list)) {
        l = choice_list_get(list);
        if (l && item < l->count)
            return &dialog_choice_table[l->first + item];
    }
    return 0;
}

unsigned char *choice_flags_ptr(unsigned short list, int item)
{
    struct dlg_list *l;

    if (choice_node_exists(list))
        return &dialog_flags_nodes[list];
    if (choice_list_exists(list)) {
        l = choice_list_get(list);
        if (l && (unsigned short)item >= l->count)
            return &dialog_flags_lists[list - 0x8000];
        return &dialog_flags_choices[l->first + (unsigned short)item];
    }
    if (choice_dyn_exists(list))
        return 0;
    return 0;
}

void choice_flags_or(unsigned short list, unsigned short item, unsigned char bits)
{
    unsigned char *p;

    p = choice_flags_ptr(list, item);
    if (p)
        *p |= bits;
}

/* 0x56120 (Ghidra counts it to choice_get_text, which falls through into it). In the original its
   "< 0x8000" branch (mov eax,[edx+dialog_text_table]; pop edx; ret) lies at 0x55EF7, in the padding
   after choice_flags_or; wcc386 lays it out in place, hence the four drafts. */
unsigned char *choice_text_lookup(text)
    unsigned short text;
{
    if (text >= 0x8000)
        return dat_0ca9c0[text - 0x8000]();
    return dialog_text_table[text];
}


void choice_node_run_callback(unsigned short node)
{
    struct dlg_node *p;

    p = choice_node_get(node);
    if (p && p->call)
        dat_0d2f6c[p->call](node);
}

void choice_list_run_callback(unsigned short list, unsigned short item)
{
    struct dlg_list *l;

    l = choice_list_get(list);
    if (l && l->call)
        dat_0d7d88[l->call](list, item);
}

char choice_node_exists(unsigned short node)
{
    if (choice_kind(node) == 0 && node < (int)*(unsigned short *)dat_0d2f6c)
        return 1;
    return 0;
}

char choice_list_exists(unsigned short list)
{
    if (choice_kind(list) == 1 && list - 0x8000 < dat_0da03a)
        return 1;
    return 0;
}

char choice_dyn_exists(unsigned short node)
{
    if (choice_kind(node) == 2 && node - 0xC000 < dat_0cb454)
        return 1;
    return 0;
}

char choice_text_is_quoted(unsigned short node)
{
    unsigned char *t;

    t = choice_get_text_id(node);
    if (t && *(signed char *)text_get(t) == '"')
        return 1;
    return 0;
}

unsigned short choice_follow(unsigned short node, unsigned short item)
{
    struct dlg_node *p;
    struct dlg_choice *c;
    unsigned short next;

    next = 0xFFFF;
    if (choice_node_exists(node)) {
        p = choice_node_get(node);
        if (p)
            next = p->next;
    }
    if (choice_list_exists(node)) {
        c = choice_item_get(node, item);
        if (c)
            next = c->next;
    }
    if (!choice_node_exists(next) && !choice_list_exists(next)) {
        if (choice_dyn_exists(next))
            next = dat_0ca9e8[next - 0xC000]();
        else
            next = 0xFFFF;
    }
    return next;
}

short choice_get_portrait(unsigned short node)
{
    struct dlg_node *p;

    p = choice_node_get(node);
    if (p)
        return p->portrait;
    return 2;
}

unsigned char *choice_get_text_id(unsigned short node)
{
    struct dlg_node *p;

    p = choice_node_get(node);
    if (p)
        return choice_text_lookup(p->text);
    return 0;
}

unsigned char *choice_get_text(unsigned short list, unsigned short item)
{
    struct dlg_choice *c;

    c = choice_item_get(list, item);
    if (c)
        return choice_text_lookup(c->text);
    return 0;
}


short choice_count(unsigned short list)
{
    struct dlg_list *l;

    l = choice_list_get(list);
    if (l)
        return l->count;
    return 0;
}

int choice_is_valid(int node, int n)
{
    if (choice_node_exists(node)) {
        if (choice_node_get(node))
            return node;
    }
    if (choice_list_exists(node)) {
        if (choice_item_get(node, n))
            return node;
    }
    return -1;
}

char choice_is_selected(unsigned short list, unsigned short item)
{
    return ((signed char *)choice_flags_ptr(list, item))[0] & 1 ? 1 : 0;
}

char choice_is_asked(unsigned short list, unsigned short item)
{
    return ((signed char *)choice_flags_ptr(list, item))[0] & 2 ? 1 : 0;
}

void choice_set_selected(unsigned short list, unsigned short item, char on)
{
    unsigned char *p;

    p = choice_flags_ptr(list, item);
    if (p) {
        if (on)
            *p |= 1;
        else
            *p &= ~1;
    }
}
