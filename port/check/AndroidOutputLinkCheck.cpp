#include <string_view>

namespace ll::io {
void defaultOutputImpl(std::string_view);
}

int main() {
    ll::io::defaultOutputImpl("LeviLamina Android output link probe");
    return 0;
}
