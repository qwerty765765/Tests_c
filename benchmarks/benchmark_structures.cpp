#include <benchmark/benchmark.h>
#include "../Array.h"
#include "../Singly_linked_list.h"
#include "../Stack.h"
#include "../Queue.h"
#include "../Avl_tree.h"

static void BM_ArrayPushBack(benchmark::State& state) {
    for (auto _ : state) {
        Array arr("bench_array");
        for (int i = 0; i < state.range(0); i++) {
            arr.pushBack("value" + std::to_string(i));
        }
    }
}
BENCHMARK(BM_ArrayPushBack)->Arg(100)->Arg(1000)->Arg(10000);

static void BM_SLLPushBack(benchmark::State& state) {
    for (auto _ : state) {
        SinglyLinkedList sll("bench_sll");
        for (int i = 0; i < state.range(0); i++) {
            sll.pushBack("value" + std::to_string(i));
        }
    }
}
BENCHMARK(BM_SLLPushBack)->Arg(100)->Arg(1000)->Arg(10000);

static void BM_StackPushPop(benchmark::State& state) {
    for (auto _ : state) {
        Stack stack("bench_stack");
        for (int i = 0; i < state.range(0); i++) {
            stack.push("value" + std::to_string(i));
        }
        for (int i = 0; i < state.range(0); i++) {
            stack.pop();
        }
    }
}
BENCHMARK(BM_StackPushPop)->Arg(100)->Arg(1000)->Arg(10000);

static void BM_TreeInsert(benchmark::State& state) {
    for (auto _ : state) {
        AVLTree tree("bench_tree");
        for (int i = 0; i < state.range(0); i++) {
            tree.insert(i);
        }
    }
}
BENCHMARK(BM_TreeInsert)->Arg(100)->Arg(1000)->Arg(5000);

static void BM_QueuePushPop(benchmark::State& state) {
    for (auto _ : state) {
        Queue queue("bench_queue");
        for (int i = 0; i < state.range(0); i++) {
            queue.push("value" + std::to_string(i));
        }
        for (int i = 0; i < state.range(0); i++) {
            queue.pop();
        }
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(100)->Arg(1000)->Arg(10000);
