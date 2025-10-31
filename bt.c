/*************************************************************************
 *
 *    > File Name:    bt.c
 *    > Author:       yushandilun
 *    > Created Time: Tue Oct 28 17:10:43 2025
 *
 ************************************************************************/

#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>

void print_call_stack() {
    void *call_stack[128];
    int frames = backtrace(call_stack, 128);
    char **strs = backtrace_symbols(call_stack, frames);

    if (strs == NULL) {
        perror("backtrace_symbols");
        return;
    }

    printf("call stack: \n");
    for (int i = 0; i < frames; i++) {
        printf("#%d %s\n", i, strs[i]);
    }

    free(strs);
}

void print_immediate_caller() {
    void *call_stack[10];
    int frames = backtrace(call_stack, 10);
    char **strs = backtrace_symbols(call_stack, frames);

    if (strs && frames > 1) {
        printf("current function: %s\n", __func__);
        printf("last caller: %s\n", strs[1]);
        if (frames > 2) {
            printf("all caller: %s\n", strs[2]);                                                                                                                                                                                                                                                                            
        }
        free(strs);
    } else {
        printf("failed to get call stack\n");
    }
}

void current_function() {
    printf("=== call info ===\n");
    print_immediate_caller();

    printf("\n=== bt ===\n");
    print_call_stack();
}

void intermediate() {
    current_function();
}

int main() {
    intermediate();
    return 0;
}
