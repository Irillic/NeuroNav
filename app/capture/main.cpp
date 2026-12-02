// capture: roadmap M2, Program 1. Lists the Basler cameras that pylon can see.
// Listing only reads what the USB driver reports; it does not open or change a camera.
// Exit codes: 0 cameras listed, 1 no camera found, 2 error.

#include <pylon/PylonIncludes.h>

#include <cstddef>
#include <exception>
#include <iostream>

#include "build_info.h"

namespace {

// Whether another program, for example pylon Viewer, has the camera open.
const char* AccessText(Pylon::EDeviceAccessiblityInfo info)
{
    switch (info) {
    case Pylon::Accessibility_Ok:                return "free";
    case Pylon::Accessibility_Opened:            return "open in another program, read-only access possible";
    case Pylon::Accessibility_OpenedExclusively: return "open in another program";
    case Pylon::Accessibility_NotReachable:      return "not reachable";
    case Pylon::Accessibility_Unknown:           return "unknown";
    }
    return "unrecognised value from pylon";
}

}  // namespace

int main()
{
    try {
        Pylon::PylonAutoInitTerm pylonRuntime;  // starts pylon here; stops it when main returns

        std::cout << "capture | commit " << kGitCommit
                  << " | pylon " << Pylon::GetPylonVersionString() << '\n';

        Pylon::CTlFactory& factory = Pylon::CTlFactory::GetInstance();
        Pylon::DeviceInfoList_t cameras;
        factory.EnumerateDevices(cameras);

        if (cameras.empty()) {
            std::cerr << "No camera found. Check that each camera is on a USB 3 port with its cable "
                         "seated, and that pylon Viewer sees it.\n";
            return 1;
        }

        std::cout << "Cameras found: " << cameras.size() << '\n';
        for (std::size_t i = 0; i < cameras.size(); ++i) {
            const Pylon::CDeviceInfo& camera = cameras[i];
            Pylon::EDeviceAccessiblityInfo access = Pylon::Accessibility_Unknown;
            factory.IsDeviceAccessible(camera, Pylon::Control, &access);
            std::cout << "  [" << i << "] " << camera.GetModelName() << '\n'
                      << "  serial " << camera.GetSerialNumber() << '\n'
                      << "  name " << camera.GetUserDefinedName() << '\n'
                      << "  class " << camera.GetDeviceClass() << '\n'
                      << "  version " << camera.GetDeviceVersion() << '\n'
                      << "  access: " << AccessText(access) << '\n';
        }
        return 0;
    }
    catch (const Pylon::GenericException& e) {
        std::cerr << "pylon error: " << e.GetDescription() << '\n';
        return 2;
    }
    catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 2;
    }
}
