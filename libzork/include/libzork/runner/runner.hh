#ifndef LIBZORK_RUNNER_RUNNER_HH
#define LIBZORK_RUNNER_RUNNER_HH

#include <memory>
#include "libzork/story/story.hh"

namespace libzork::runner {

class Runner {
protected:
    std::unique_ptr<story::Story> story_;
public:
    Runner(std::unique_ptr<story::Story> story) : story_(std::move(story)) {}
    virtual ~Runner() = default;
    virtual void run() = 0;
};

} // namespace libzork::runner

#endif // LIBZORK_RUNNER_RUNNER_HH
