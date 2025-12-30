#include "NinjaBackend.hpp"
#include "JsonLoader.hpp"
#include <json.hpp>
#include <fstream>

namespace fusion {

    using json = nlohmann::json;

    Result<Project> JsonLoader::load(const LoadOptions& opt) {
        std::ifstream file(opt.configPath);
        if (!file) {
            return Result<Project>::fail(ErrorCode::ConfigNotFound, " Couldn't find " + opt.configPath.string());
        }

        json j;
        try {
            file >> j;
        } catch (const std::exception& e) {
            return Result<Project>::fail(ErrorCode::ConfigInvalid, std::string("Error to parse JSON: ") + e.what());
        }

        Project project;
        project.name = j.value("name", "unnamed");

        Target t;
        t.name = project.name;
        for (auto& src : j["sources"]) {
            t.sources.push_back(src.get<std::string>());
        }
        t.comp.flags.push_back(j.value("cflags", ""));
        t.link.flags.push_back(j.value("ldflags", ""));

        project.targets.push_back(t);

        return Result<Project>::ok(project);
    }
} // namespace fusion
