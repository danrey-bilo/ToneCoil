// Bit-exact MKL real FFT (see MklFftExact.h). Includes the generated translation.
#include "MklFftExact.h"
#include "SbtRuntime.h"
#include <algorithm>

#if defined(__clang__)
 #pragma clang fp contract(off)
#endif

namespace reyfx { namespace sbt {
#include "MklFftSbtData.inc"
#include "MklFftSbt.inc"

static const SbtImageDesc* findImage (int n, bool fwd)
{
    for (const SbtImageDesc& d : kSbtImages) if (d.n == n && (d.forward != 0) == fwd) return &d;
    return nullptr;
}
}}

namespace reyfx
{

struct MklFftExact::Impl
{
    sbt::SbtContext f, i;
};

MklFftExact::MklFftExact() = default;
MklFftExact::~MklFftExact() = default;
MklFftExact::MklFftExact (MklFftExact&&) noexcept = default;
MklFftExact& MklFftExact::operator= (MklFftExact&&) noexcept = default;

bool MklFftExact::supported (int size) { return sbt::findImage (size, true) && sbt::findImage (size, false); }

bool MklFftExact::init (int size)
{
    const sbt::SbtImageDesc* fd = sbt::findImage (size, true);
    const sbt::SbtImageDesc* id = sbt::findImage (size, false);
    if (! fd || ! id) return false;
    impl = std::make_unique<Impl>();
    impl->f.init (*fd, sbt::kSbtPool, sbt::kSbtImagePages, sbt::kSbtImageAddr);
    impl->i.init (*id, sbt::kSbtPool, sbt::kSbtImagePages, sbt::kSbtImageAddr);
    n = size;
    // Warm FFT scratch during setup.
    std::vector<float> scratch(size + 18, 0.0f);
    auto* io = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(scratch.data()) + 63) & ~uintptr_t(63));
    io[0] = 1.0f;
    forward(io);
    inverse(io);
    return true;
}

void MklFftExact::forward (float* io)
{
    sbt::SbtContext& c = impl->f;
    c.heapUsed = 0;
    sbt::sbtRun (c, c.desc->entry, c.handle, (uint64_t) io, 0, 0);
}

void MklFftExact::inverse (float* io)
{
    sbt::SbtContext& c = impl->i;
    c.heapUsed = 0;
    sbt::sbtRun (c, c.desc->entry, c.handle, (uint64_t) io, 0, 0);
}

} // namespace reyfx
