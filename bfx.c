#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAPE_SIZE 30000
#define MAX_INST 100000

unsigned char tape[TAPE_SIZE];
int ptr = 0;

typedef struct {
    char op;
    int count;
} Inst;

Inst prog[MAX_INST];
int pc = 0;
int jump_table[MAX_INST];

void build_jumps(int len) {
    int stack[MAX_INST], sp = 0;
    for (int i = 0; i < len; i++) jump_table[i] = -1;
    
    for (int i = 0; i < len; i++) {
        if (prog[i].op == '[') stack[sp++] = i;
        else if (prog[i].op == ']' && sp > 0) {
            int match = stack[--sp];
            jump_table[match] = i;
            jump_table[i] = match;
        }
    }
}

void parse(const char *code) {
    pc = 0;
    for (int i = 0; code[i]; i++) {
        char c = code[i];
        if (c == '{') {
            while (code[i] && code[i] != '}') i++;
            continue;
        }
        
        int count = 1;
        if (strchr("><+-.,[]", c)) {
            if (isdigit(code[i+1])) {
                count = 0;
                while (isdigit(code[i+1])) {
                    count = count * 10 + (code[++i] - '0');
                }
            }
            prog[pc].op = c;
            prog[pc++].count = count;
        }
        else if (c == '=') {
            int value = 0;
            while (isdigit(code[i+1])) {
                value = value * 10 + (code[++i] - '0');
            }
            // [-]
            prog[pc].op = '['; prog[pc++].count = 1;
            prog[pc].op = '-'; prog[pc++].count = 1;
            prog[pc].op = ']'; prog[pc++].count = 1;
            // +N
            if (value > 0) {
                prog[pc].op = '+'; prog[pc++].count = value;
            }
        }
    }
    build_jumps(pc);
}

void execute() {
    for (int i = 0; i < pc; ) {
        Inst *inst = &prog[i];
        switch (inst->op) {
            case '>': ptr = (ptr + inst->count) % TAPE_SIZE; i++; break;
            case '<': ptr = (ptr - inst->count % TAPE_SIZE + TAPE_SIZE) % TAPE_SIZE; i++; break;
            case '+': tape[ptr] = (tape[ptr] + inst->count) % 256; i++; break;
            case '-': tape[ptr] = (tape[ptr] - inst->count % 256 + 256) % 256; i++; break;
            case '.': for (int j = 0; j < inst->count; j++) putchar(tape[ptr]); i++; break;
            case ',': 
                for (int j = 0; j < inst->count; j++) {
                    int ch = getchar();
                    tape[ptr] = (ch == EOF) ? 0 : ch;
                }
                i++; 
                break;
            case '[': 
                if (tape[ptr] == 0) i = jump_table[i]; 
                i++; 
                break;
            case ']': 
                if (tape[ptr] != 0) i = jump_table[i]; 
                else i++; 
                break;
            default: i++;
        }
    }
}

void repl() {
    char line[1024];
    while (1) {
        printf("\r%05d | %03d $ ", ptr, tape[ptr]);
        fflush(stdout);
        
        if (!fgets(line, sizeof(line), stdin)) break;
        line[strcspn(line, "\n")] = 0;
        
        if (strcmp(line, "quit") == 0 || strcmp(line, "exit") == 0) break;
        if (line[0] == '\0') continue;
        
        parse(line);
        execute();
        
        // Check if had output
        int had_output = 0;
        for (int i = 0; i < pc; i++) {
            if (prog[i].op == '.') { had_output = 1; break; }
        }
        if (had_output) printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        repl();
    } else if (argc == 2) {
        FILE *f = fopen(argv[1], "r");
        if (f) {
            fseek(f, 0, SEEK_END);
            long size = ftell(f);
            fseek(f, 0, SEEK_SET);
            char *code = malloc(size + 1);
            fread(code, 1, size, f);
            code[size] = 0;
            fclose(f);
            parse(code);
            execute();
            free(code);
        } else {
            parse(argv[1]);
            execute();
        }
    } else {
        printf("Usage: %s [file.bfx | code]\n", argv[0]);
        return 1;
    }
    printf("\n");
    return 0;
}
