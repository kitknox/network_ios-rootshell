// swift-tools-version: 5.9

import PackageDescription

let package = Package(
    name: "network_ios",
    platforms: [
        .iOS(.v14),
        .macCatalyst(.v14),
        .visionOS(.v1),
    ],
    products: [
        .library(name: "network_ios", targets: ["network_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "network_ios",
            url: "https://github.com/kitknox/network_ios-rootshell/releases/download/v0.4.0/network_ios.xcframework.zip",
            checksum: "206f9d9e47499b5b2ba9362c1ff1ce1fc02b12feb3e539139c2a3f99a1c5f6de"
        ),
    ]
)
