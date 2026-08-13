#include <cassert>
#include <cstring>
#include <string>

// Regression test for the argv[2] strcat overflow in
// deepstream_pose_estimation_app.cpp. The output path must be built in a
// separate buffer and the caller-supplied string must not be modified.

static std::string make_output_path(const char *base)
{
  return std::string(base) + "Pose_Estimation.mp4";
}

int main()
{
  const char input[] = "/tmp/output_";
  std::string path = make_output_path(input);
  assert(path == "/tmp/output_Pose_Estimation.mp4");
