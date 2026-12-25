#define MAX_NODES 64

enum { START = 1, STOP, TIME, HEARTBIT, FAILED };

typedef struct {
    long type;
    int id;
    int interval;
    int depth;
    int path[MAX_NODES];
} Request;

typedef struct {
    long type;
    int id;
    int pid;
    long long value;
} Reply;

long long now_ms();
int send_next(Request *r);
int worker(int id, int queue, int answers, int interval);

int command(char *line);
int init_tree();
void create(int id, int parent);
void remove_node(int id);
void execute(int id, int command);
void heartbit(int interval);
void check_nodes();
void finish();
int delay_ms();
