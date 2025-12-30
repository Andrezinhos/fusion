#pragma once

#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <filesystem>
#include <fstream>   // std::ofstream
#include <cstdint>   // uint8_t
#include <utility>   // std::move

namespace fusion {

    // -------------------------
    // Erros e resultado padrão
    // -------------------------
    enum class ErrorCode : uint8_t {
        None = 0,
        ConfigNotFound,
        ConfigInvalid,
        MissingField,
        IOFailure,
        BackendFail,
    };

    struct Error {
        ErrorCode code {ErrorCode::None};
        std::string message;
    };

    template <typename T>
    struct Result {
        std::optional<T> value;
        std::optional<Error> error;

        static Result ok(T v) {
            return Result{std::optional<T>(std::move(v)), std::nullopt};
        }

        static Result fail(ErrorCode c, std::string m) {
            return Result{std::nullopt, Error{c, std::move(m)}};
        }

        bool has_value() const { return value.has_value(); }
    };

    using StrList = std::vector<std::string>;
    namespace fs = std::filesystem;

    // -------------------------
    // Tipos básicos e utilitários
    // -------------------------
    enum class Language : uint8_t { C, CXX };

    enum class OutputKind : uint8_t {
        Executable,
        StaticLib,
        SharedLib
    };

    struct PathPair {
        fs::path source;
        fs::path object;
    };

    struct IncludeDir {
        fs::path path;
        bool system {false}; // -isystem vs -I
    };

    // -------------------------
    // Opções de compilação/linkagem
    // -------------------------
    struct CompilerOptions {
        Language lang {Language::CXX};
        StrList defines;                 // -DNAME[=VALUE]
        std::vector<IncludeDir> includes;
        StrList flags;                   // ex: -O2 -Wall
        std::optional<std::string> compiler; // gcc/clang/msvc
        std::optional<std::string> stdver;   // ex: c++20, c11
    };

    struct LinkerOptions {
        OutputKind kind {OutputKind::Executable};
        StrList libs;                    // -lfoo
        std::vector<fs::path> libDirs;  // -Lpath
        StrList flags;                   // flags extras de link
        std::optional<std::string> linker; // g++, clang++, lld, etc.
    };

    // -------------------------
    // Target (alvo) e projeto
    // -------------------------
    struct Target {
        std::string name;
        OutputKind kind {OutputKind::Executable};
        std::vector<fs::path> sources;
        CompilerOptions comp;
        LinkerOptions link;
        fs::path outputBuildDir {".Fson/build"};
        fs::path outputBinDir {".Fson/bin"};
        std::optional<fs::path> outputPath; // caminho final opcional
    };

    struct Project {
        std::string name;
        fs::path rootDir {"."};
        std::vector<Target> targets;
    };

    struct LoadOptions {
        fs::path configPath { fs::absolute(".Fson/project.json")};
    };

    class ConfigLoader {
    public:
        virtual ~ConfigLoader() = default;
        virtual Result<Project> load(const LoadOptions& opt) = 0;
    };

    // -------------------------
    // Backend de build (Ninja, etc.)
    // -------------------------
    struct BackendOutput {
        fs::path buildFile; // ex: build.ninja
    };

    class BuildBackend {
    public:
        virtual ~BuildBackend() = default;

        // Gera os arquivos de build (não executa)
        virtual Result<BackendOutput> generate(const Project& project) = 0;

        // Opcional: executa o backend (ex: chamar "ninja")
        virtual Result<int> run(const Project& project) = 0;
    };

    // -------------------------
    // Ninja backend (interface)
    // -------------------------

    struct NinjaOptions {
        fs::path file {"build.ninja"};
        std::string cc {"gcc"};
        std::string cxx {"g++"};
        std::string ar {"ar"};
        std::string ld {"g++"};
    };

    class NinjaBackend : public BuildBackend {
    public:
        explicit NinjaBackend(NinjaOptions opts = {}) : options_(std::move(opts)) {}

        Result<BackendOutput> generate(const Project& project) override;
        Result<int> run(const Project& project) override;

    private:
        NinjaOptions options_;

        // Helpers internos (assinaturas; implementar no .cpp)
        Result<bool> writeHeader(std::ofstream& out);
        Result<bool> writeRules(std::ofstream& out);
        Result<bool> writeTarget(std::ofstream& out, const Project& project, const Target& t);

        static std::string join(const StrList& xs, const std::string& sep);
        static fs::path objectPath(const fs::path& src, const fs::path& outDir);
    };

    // -------------------------
    // API de alto nível
    // -------------------------
    struct BuildOptions {
        LoadOptions load;
        bool autoRun {true}; // gerar e rodar
    };

    Result<int> build(const BuildOptions& opts, ConfigLoader& loader, BuildBackend& backend);

} // namespace fusion
