// swift-tools-version: 6.2

import PackageDescription

let package = Package(
    name: "network_ios",
    platforms: [
        .iOS(.v18),
        .macCatalyst(.v18),
        .visionOS(.v26),
    ],
    products: [
        .library(name: "network_ios", targets: ["network_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "network_ios",
            url: "https://github.com/kitknox/network_ios-rootshell/releases/download/v0.4.1/network_ios.xcframework.zip",
            checksum: "646cd6ba26cba29a22fa30b7005233ca3d427f597adfbb92406a2e4adaffa398"
        ),
    ]
)
