#include <benchmark/benchmark.h>
#include "../Array.h"
#include "../Singly_linked_list.h"
#include "../Avl_tree.h"
#include "../Hash_table.h"

static void BM_ArrayInsertMiddle(benchmark::State& state) {
    for (auto _ : state) {
        Array arr("bench_array");
        // Сначала заполняем массив
        for (int i = 0; i < state.range(0); i++) {
            arr.pushBack("value" + std::to_string(i));
        }
        // Затем вставляем в середину
        arr.insert(state.range(0)/2, "middle_value");
    }
}
BENCHMARK(BM_ArrayInsertMiddle)->Arg(100)->Arg(1000)->Arg(5000);

static void BM_SLLInsertMiddle(benchmark::State& state) {
    for (auto _ : state) {
        SinglyLinkedList sll("bench_sll");
        // Заполняем список
        for (int i = 0; i < state.range(0); i++) {
            sll.pushBack("value" + std::to_string(i));
        }
        // Вставляем после первого элемента
        sll.insertAfter("value0", "middle_value");
    }
}
BENCHMARK(BM_SLLInsertMiddle)->Arg(100)->Arg(1000)->Arg(5000);

static void BM_TreeSearch(benchmark::State& state) {
    AVLTree tree("bench_tree");
    // Заполняем дерево
    for (int i = 0; i < state.range(0); i++) {
        tree.insert(i);
    }
    
    for (auto _ : state) {
        // Ищем случайный элемент
        tree.search(state.range(0)/2);
    }
}
BENCHMARK(BM_TreeSearch)->Arg(100)->Arg(1000)->Arg(10000);

static void BM_HashTableInsertSearch(benchmark::State& state) {
    for (auto _ : state) {
        HashTable table("bench_hash");
        for (int i = 0; i < state.range(0); i++) {
            table.insert("key" + std::to_string(i), "value" + std::to_string(i));
        }
        // Ищем элемент
        std::string value;
        table.search("key" + std::to_string(state.range(0)/2), value);
    }
}
BENCHMARK(BM_HashTableInsertSearch)->Arg(100)->Arg(1000)->Arg(10000);
