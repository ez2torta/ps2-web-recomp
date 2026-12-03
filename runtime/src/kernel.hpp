#pragma once

#include "ps2/cpu.hpp"

#include <cstdint>
#include <vector>
#include <functional>

namespace ps2::state {
class Stream;
}

namespace ps2::kernel {

void state(ps2::state::Stream &s);
std::function<void()> alarm_action(int id);

void reset();
void start_main_thread(std::uint32_t entry, std::uint32_t gp, std::uint32_t argc, std::uint32_t argv);
void handle_syscall(Cpu &c, std::uint32_t pc);
void service(Cpu &c);
bool must_unwind();
bool in_handler();
bool interruptible();
int current_thread();
void on_vblank_start();
void on_hblank();
void wake_idle();
void dump();

// For a host that runs the EE code itself (no EE threads here) and only borrows this kernel's objects
// from a loaded snapshot: the DMAC handlers and the semaphores, used without blocking.
struct HostHandler {
    std::uint32_t address, arg, gp;
};
std::vector<HostHandler> host_dmac_handlers(unsigned channel);
int host_sema_count(int id);                       // -1: no such semaphore
bool host_sema_signal(int id);                     // count + 1 (waiting EE threads are not woken)
bool host_sema_take(int id);                       // count - 1 if it is positive
int host_sema_create(int init, int max, std::uint32_t attr, std::uint32_t option);
bool host_sema_refer(int id, int &count, int &max, int &init, int &waiters, std::uint32_t &attr, std::uint32_t &option);


}
