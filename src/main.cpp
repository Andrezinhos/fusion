    #include <iostream>
    #include <string>
    #include <filesystem>
    #include "NinjaBackend.hpp"
    #include "JsonLoader.hpp"
    #include "json.hpp"

    using namespace fusion;
    using json = nlohmann::json;

    namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if(argc < 2){
        std::cout << "Use: fusion <command>\n";
        std::cout << "Avaible Commands:\n";
        std::cout << " create - make the project structure folders\n";
        std::cout << " build - generates build.ninja\n";
        std::cout << " run - execute ninja\n";
        std::cout << " clean - remove arquivos de build\n";
        return 0;
    }

    std::string cmd = argv[1];

    NinjaBackend back;
    JsonLoader loader;
    LoadOptions load;
    std::string nameSrc;
    std::string nameHeaders;
    fs::path FsonDir = ".Fson";

    if (argc > 1) { 
        
        if (cmd == "create") {
            fs::create_directory(FsonDir);

            std::cout << "Type the source folder: ";
            std::cin >> nameSrc;

            std::cout << "Type the headers folder: ";
            std::cin >> nameHeaders;

            fs::create_directories(FsonDir / nameSrc);
            fs::create_directories(FsonDir / nameHeaders);
            fs::create_directory(FsonDir / "bin");
            fs::create_directory(FsonDir / "build");
            fs::create_directory("bin");
            fs::create_directory("headers");
            fs::create_directory("src");

            std::vector<std::string> srcFiles;
            for (auto& entry : fs::recursive_directory_iterator(FsonDir / nameSrc)) {
                auto ext = entry.path().extension();
                if (entry.is_regular_file() && ext == ".cpp" || entry.is_regular_file() && ext == ".c") {
                    srcFiles.push_back(entry.path().string());
                }
            }
            
            json j; 
            j["name"] = "fusion"; 
            j["sources"] = srcFiles;
            j["cflags_c"] = "-std=c11 -Wall -O2"; 
            j["cflags_cxx"] = "-std=c++17 -Wall -O2"; 
            j["ldflags"] = "";
            std::ofstream f(FsonDir / "project.json");
            f << j.dump(4);
            std::cout << "Structure successfully created\n";
        }
        else if (cmd == "build") {
            BuildOptions opts;
            opts.load = load;
            opts.autoRun = false;

            auto res = fusion::build(opts, loader, back);
            if (!res.has_value()){
                std::cerr << "Error " << res.error->message << "\n";
                return 1;
            }
            std::cout << "File " << *res.value << " generate\n";
        }
        else if (cmd == "update"){
            std::ifstream in(FsonDir / "project.json");
            json j;
            in >> j;

            fs::path srcDir = FsonDir / ("src");

            std::vector<std::string> srcFiles;  
            for (auto& entry : fs::recursive_directory_iterator(srcDir)) {
                auto ext = entry.path().extension();
                if (entry.is_regular_file() && ext == ".cpp" || entry.is_regular_file() && ext == ".c") {
                    srcFiles.push_back(entry.path().string());
                }
            }

            j["sources"] = srcFiles;
            std::ofstream f(FsonDir / "project.json");
            f << j.dump(4);
            std::cout << "Update Complete\n";
        }
        else if (cmd == "run"){
            auto projres = loader.load(load);
            if (!projres.has_value()) {
                std::cerr << "Erro " << projres.error->message << "\n";
                return 1;
            }
            auto runres = back.run(*projres.value);
            if (!runres.has_value()){
                std::cerr << "Erro " << runres.error->message << "\n";
                return 1;
            }
            std::cout << "Build Complete\n";
        }
        else if(cmd == "help"){
            std::cout << "Use: fusion <command>\n";
            std::cout << "Avaible Commands:\n";
            std::cout << " create - make the project structure folders\n";
            std::cout << " build - generates build.ninja\n";
            std::cout << " run - execute ninja\n";
            std::cout << " update - updates the JSON for Ninja\n";
            return 0;
        }
        else if (cmd == "-v" || cmd == "--version"){
            std::cout << "Fusion Build System v0.3.1 - SQC Tech";
        } else {
            std::cerr << "Unknow command: " << cmd << "\n";
            return 1;
        }
    }   
    return 0;
}