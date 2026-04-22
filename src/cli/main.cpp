#include <iostream>
#include <string>

#include <ptk/core/Boolean.h>
#include <ptk/core/Measure.h>
#include <ptk/core/Primitives.h>
#include <ptk/core/Repair.h>
#include <ptk/core/StepIO.h>
#include <ptk/core/Stitch.h>
#include <ptk/core/Transform.h>
#include <ptk/core/FlowDomain.h>
#include <ptk/core/MidSurface.h>

static void usage() {
  std::cout
    << "ptk_cli commands:\n"
    << "  read-step <in.step> <out.step>                 (roundtrip)\n"
    << "  box <dx> <dy> <dz> <out.step>\n"
    << "  fuse <a.step> <b.step> <out.step>\n"
    << "  cut <a.step> <b.step> <out.step>\n"
    << "  common <a.step> <b.step> <out.step>\n"
    << "  translate <in.step> <dx> <dy> <dz> <out.step>\n"
    << "  rotateZ <in.step> <deg> <out.step>\n"
    << "  heal <in.step> <out.step>\n"
    << "  stitch <in.step> <out.step>\n"
    << "  measure <in.step>\n"
    << "  outer-domain-box <in.step> <scale> <padding> <out.step>\n"
    << "  midsurface-bbox <in.step> <out.step>\n";
}

template <class RT>
static int fail(const RT& r) {
  std::cerr << "ERROR: " << r.message << "\n";
  return 1;
}

int main(int argc, char** argv) {
  if (argc < 2) {
    usage();
    return 2;
  }
  const std::string cmd = argv[1];

  if (cmd == "read-step") {
    if (argc != 4) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto w = ptk::stepio::writeStep(s.value, argv[3]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "box") {
    if (argc != 6) return (usage(), 2);
    const double dx = std::stod(argv[2]);
    const double dy = std::stod(argv[3]);
    const double dz = std::stod(argv[4]);
    auto s = ptk::prim::box(dx, dy, dz);
    if (!s) return fail(s);
    auto w = ptk::stepio::writeStep(s.value, argv[5]);
    if (!w) return fail(w);
    return 0;
  }

  auto read2 = [&](const char* a, const char* b) {
    auto sa = ptk::stepio::readStep(a);
    if (!sa) return ptk::ResultT<std::pair<ptk::Shape, ptk::Shape>>::error(sa.message);
    auto sb = ptk::stepio::readStep(b);
    if (!sb) return ptk::ResultT<std::pair<ptk::Shape, ptk::Shape>>::error(sb.message);
    return ptk::ResultT<std::pair<ptk::Shape, ptk::Shape>>::ok({sa.value, sb.value});
  };

  if (cmd == "fuse" || cmd == "cut" || cmd == "common") {
    if (argc != 5) return (usage(), 2);
    auto ab = read2(argv[2], argv[3]);
    if (!ab) return fail(ab);
    ptk::ResultT<ptk::Shape> out = (cmd == "fuse") ? ptk::boolean::fuse(ab.value.first, ab.value.second)
                              : (cmd == "cut") ? ptk::boolean::cut(ab.value.first, ab.value.second)
                                               : ptk::boolean::common(ab.value.first, ab.value.second);
    if (!out) return fail(out);
    auto w = ptk::stepio::writeStep(out.value, argv[4]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "translate") {
    if (argc != 7) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto t = ptk::xform::translate(s.value, std::stod(argv[3]), std::stod(argv[4]), std::stod(argv[5]));
    if (!t) return fail(t);
    auto w = ptk::stepio::writeStep(t.value, argv[6]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "rotateZ") {
    if (argc != 5) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto t = ptk::xform::rotateAxisAngleDeg(s.value, 0, 0, 1, std::stod(argv[3]));
    if (!t) return fail(t);
    auto w = ptk::stepio::writeStep(t.value, argv[4]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "heal") {
    if (argc != 4) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto h = ptk::repair::heal(s.value);
    if (!h) return fail(h);
    auto w = ptk::stepio::writeStep(h.value, argv[3]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "stitch") {
    if (argc != 4) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto h = ptk::stitch::sew(s.value);
    if (!h) return fail(h);
    auto w = ptk::stepio::writeStep(h.value, argv[3]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "measure") {
    if (argc != 3) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto v = ptk::measure::volume(s.value);
    if (!v) return fail(v);
    auto a = ptk::measure::area(s.value);
    if (!a) return fail(a);
    std::cout << "volume=" << v.value << "\n";
    std::cout << "area=" << a.value << "\n";
    return 0;
  }

  if (cmd == "outer-domain-box") {
    if (argc != 6) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    ptk::flow::FarfieldBoxOptions opt;
    opt.scale = std::stod(argv[3]);
    opt.padding = std::stod(argv[4]);
    auto d = ptk::flow::extractOuterDomainBox(s.value, opt);
    if (!d) return fail(d);
    auto w = ptk::stepio::writeStep(d.value, argv[5]);
    if (!w) return fail(w);
    return 0;
  }

  if (cmd == "midsurface-bbox") {
    if (argc != 4) return (usage(), 2);
    auto s = ptk::stepio::readStep(argv[2]);
    if (!s) return fail(s);
    auto m = ptk::midsurface::planarMidSurfaceApprox(s.value);
    if (!m) return fail(m);
    auto w = ptk::stepio::writeStep(m.value, argv[3]);
    if (!w) return fail(w);
    return 0;
  }

  usage();
  return 2;
}

