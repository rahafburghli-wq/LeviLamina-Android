#include "ll/api/io/StdoutRedirector.h"

#include <cstdio>
#include <unistd.h>

namespace ll::io {
namespace {

void redirectChannel(int outputFd, int streamFd, int& previousFd, FILE* stream) {
    if (outputFd < 0) {
        return;
    }

    (void)std::fflush(stream);
    const int savedFd = ::dup(streamFd);
    if (savedFd < 0) {
        return;
    }

    if (::dup2(outputFd, streamFd) < 0) {
        (void)::close(savedFd);
        return;
    }

    previousFd = savedFd;
    (void)::setvbuf(stream, nullptr, _IONBF, 0);
}

void restoreChannel(int streamFd, int& previousFd, FILE* stream) {
    if (previousFd < 0) {
        return;
    }

    (void)std::fflush(stream);
    (void)::dup2(previousFd, streamFd);
    (void)::close(previousFd);
    previousFd = -1;
}

} // namespace

StdoutRedirector::StdoutRedirector(internal::FileHandleT outputFd, ProcessChannel channels) {
    if (channels & StandardOutput) {
        redirectChannel(outputFd, STDOUT_FILENO, oldStdout, stdout);
    }
    if (channels & StandardError) {
        redirectChannel(outputFd, STDERR_FILENO, oldStderr, stderr);
    }
}

StdoutRedirector::~StdoutRedirector() {
    restoreChannel(STDOUT_FILENO, oldStdout, stdout);
    restoreChannel(STDERR_FILENO, oldStderr, stderr);
}

} // namespace ll::io
