#include "Main.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <json-file-path>\n";
        return 1;
    }
    Main app(argv[1]);
    return app.main();
}
