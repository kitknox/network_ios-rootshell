// use it from root folder:
// `swift run --package-path xcfs build`

import FMake
import Foundation

OutputLevel.default = .error

enum Config {
    static let iOSSystemVersion = "v3.0.1"
    static let iOSSystemRoot    = "https://github.com/holzschu"

    static var iOSSystemErrorHURL: String {
        "\(iOSSystemRoot)/ios_system/releases/download/\(iOSSystemVersion)/ios_error.h"
    }
}

// Use the local ios_error.h (in xcfs/) instead of downloading the old
// release version, which lacks cooperative cancellation macros.
try sh("cp xcfs/ios_error.h ios_error.h")

// Platforms supported by FMake
// Note: Catalyst disabled due to xcodebuild xcframework linking issue
let platforms: [Platform] = [.iPhoneOS, .iPhoneSimulator, .Catalyst]

// Additional platforms to build (visionOS - not yet supported by FMake)
let additionalPlatforms = ["xros", "xrsimulator"]  // visionOS and visionOS Simulator

let schemes = [ "network_ios" ]

var checksums: [[String?]] = []

for scheme in schemes {
    // Build archives for FMake-supported platforms
    // Exclude x86_64 from simulator since ios_system doesn't support it
    try xbArchive(
        dirPath: ".build",
        project: "network_ios",
        scheme: scheme,
        platforms: platforms.map { ($0, excludedArchs: $0 == .iPhoneSimulator ? [.x86_64] : []) }
    )

    // Build archives for visionOS platforms manually
    for platform in additionalPlatforms {
        let archivePath = ".build/\(scheme)-\(platform).xcarchive"
        let sdk = platform

        print("Building \(scheme) for \(platform)...")
        try sh("""
            xcodebuild archive -project network_ios.xcodeproj -scheme \(scheme) -sdk \(sdk) \
            -archivePath \(archivePath) \
            BUILD_FOR_DISTRIBUTION=YES SKIP_INSTALL=NO ENABLE_BITCODE=YES \
            EXCLUDED_ARCHS=x86_64
            """)
    }

    // Create XCFramework with all platforms
    try cd(".build") {
        var frameworkArgs = ""
        let frameworkName = scheme
        let currentDir = FileManager.default.currentDirectoryPath

        // Add FMake-built platform archives
        for p in platforms {
            let xcarchive = "\(currentDir)/\(scheme)-\(p).xcarchive"
            let framework = "\(xcarchive)/Products/Library/Frameworks/\(frameworkName).framework"
            let dsym = "\(xcarchive)/dSYMs/\(frameworkName).framework.dSYM"
            frameworkArgs += " -framework \(framework) -debug-symbols \(dsym)"
        }

        // Add visionOS platform archives
        for platform in additionalPlatforms {
            let xcarchive = "\(currentDir)/\(scheme)-\(platform).xcarchive"
            let framework = "\(xcarchive)/Products/Library/Frameworks/\(frameworkName).framework"
            let dsym = "\(xcarchive)/dSYMs/\(frameworkName).framework.dSYM"
            frameworkArgs += " -framework \(framework) -debug-symbols \(dsym)"
        }

        // Remove old xcframework and create new one with all platforms
        try sh("rm -rf \(scheme).xcframework")
        print("Creating XCFramework with command:")
        print("xcodebuild -create-xcframework \(frameworkArgs) -output \(scheme).xcframework")
        try sh("xcodebuild -create-xcframework \(frameworkArgs) -output \(scheme).xcframework")

        // ios_system's getopt updates thread-local state only.
        try sh("""
            set -e
            for binary in \(scheme).xcframework/*/\(scheme).framework/\(scheme); do
                imports=$(xcrun nm -arch all -u "$binary")
                if echo "$imports" | grep -E '^_opt(arg|ind|err|opt|reset)$'; then
                    echo "error: $binary imports global getopt state. Include ios_thread_getopt.h" >&2
                    exit 1
                fi
            done
            """)

        // Zip and generate checksum
        let zip = "\(scheme).xcframework.zip"
        try sh("zip --symlinks -r \(zip) \(scheme).xcframework")
        let chksum = try sha(path: zip)
        checksums.append([zip, chksum])
    }
}

var releaseNotes =
"""
Release notes:

\( checksums.markdown(headers: "File", "SHA 256") )

"""

try write(content: releaseNotes, atPath: ".build/release.md")

