#include "pl/Mod.hpp"

// This object exists only in the adapter compile target. It verifies the
// current Android PreLoader C++ lifecycle registration contract; it is not
// an installable LeviLamina module and does not initialize Minecraft.
namespace {

struct PreLoaderLifecycleCompileProbe {
    bool load(pl::mod::ModContext&) { return true; }
    bool enable(pl::mod::ModContext&) { return true; }
    bool disable(pl::mod::ModContext&) { return true; }
    bool unload(pl::mod::ModContext&) { return true; }
};

} // namespace

PL_REGISTER_MOD(PreLoaderLifecycleCompileProbe, PreLoaderLifecycleCompileProbe{});
