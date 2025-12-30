#pragma once
#include "NinjaBackend.hpp"

namespace fusion {

class JsonLoader : public ConfigLoader {
public:
    Result<Project> load(const LoadOptions& opt) override;
};

} // namespace fusion
