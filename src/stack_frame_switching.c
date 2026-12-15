#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>

/* stack segment include bp pointer, sp pointer and the lenth of stack */
struct Stack 
{
    uint64_t *bp;
    uint64_t *sp;
    uint64_t len;
};

/* test segment */
struct Text
{
    uint64_t *ip;
    uint64_t len;
};

/* parameter segment */
struct Param
{
    int *param;
    unsigned int len;
};

/* configure the inital state of the stack */
static void stack_init(struct Stack *stack_ptr, uint64_t *stack_space)
{
    stack_ptr->sp = stack_space;
    
    /* inital sp pointer is lower than bp */
    stack_ptr->bp = stack_ptr->sp + 1;
}

/* push a element into stack */
static void stack_push(struct Stack *stack_ptr, int64_t val)
{
    *stack_ptr->sp = val;
    stack_ptr->sp++;
}

/* pop a element into stack */
static void stack_pop(struct Stack *stack_ptr, int64_t *val)
{
    stack_ptr->sp--;
    *val = *stack_ptr->sp;
}

/* simulate to call a function */
static void call(struct Stack *stack_ptr, struct Text *text_ptr, struct Param *param_ptr)
{
    for(int i = 0; i < param_ptr->len; i++)
    {
        stack_push(stack_ptr, (int64_t)param_ptr->param[i]);
    }
    
    text_ptr->ip += 1;
    stack_push(stack_ptr, (int64_t)text_ptr->ip);

    stack_push(stack_ptr, (int64_t)stack_ptr->bp);

    stack_ptr->bp = stack_ptr->sp;
}

/* simulate to return from a calling */
static void ret(struct Stack *stack_ptr, struct Text *text_ptr)
{
    stack_ptr->sp = stack_ptr->bp;

    uint64_t bp;
    stack_pop(stack_ptr, &bp);
    stack_ptr->bp = (uint64_t *)bp;
    
    int64_t ip;
    stack_pop(stack_ptr, &ip);
    text_ptr->ip = (uint64_t *)ip;
}

/* print out the elements in stack space */
static void print_out(char *stage_name, uint64_t *stack_space, unsigned int len, struct Stack *stack_ptr, struct Text *text_ptr)
{
    printf("----------%s start----------\n",stage_name);
    for (int i = 0; i < len; i++)
    {
        printf("stack[%d]: %" PRIu64 "\n", i, stack_space[i]);
    }
    printf("sp: %p, bp: %p, ip:%p\n", stack_ptr->sp, stack_ptr->bp, text_ptr->ip);
}

int main()
{
    struct Stack main_stack = 
    {
        .len = 10,
    };
    uint64_t *stack_space = malloc(sizeof(uint64_t) * main_stack.len);
    if (!stack_space)
    {
        printf("Error while malloc stack space!\n");
        goto stack_space_err;
    }

    struct Text main_text =
    {
        .ip = malloc(sizeof(uint64_t)),
        .len = 10,
    };
    if (!main_text.ip)
    {
        printf("Error while maoolc ip space!\n");
        goto ip_err;
    }

    struct Param main_param =
    {
        .len = 3,
    };
    main_param.param = malloc(sizeof(int) * main_param.len);
    if (!main_param.param)
    {
        printf("Error while malloc parameter space!\n");
        goto param_err;
    }
    
    for (int i = 0; i < main_param.len; i++)
    {
        main_param.param[i] = i;
    }

    stack_init(&main_stack, stack_space);

    char *stage_initial = "stage initial";
    print_out(stage_initial, stack_space, main_stack.len, &main_stack, &main_text);

    call(&main_stack, &main_text, &main_param);
    
    char *stage_after_call = "stage after call";
    print_out(stage_after_call, stack_space, main_stack.len, &main_stack, &main_text);

    ret(&main_stack, &main_text);

    char *stage_after_ret = "stage after ret";
    print_out(stage_after_ret, stack_space, main_stack.len, &main_stack, &main_text);

param_err:
    free(main_param.param);

ip_err:
    free(stack_space);    

stack_space_err:
    return 0;
}