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
            url: "https://github.com/kitknox/network_ios-rootshell/releases/download/v0.4.2/network_ios.xcframework.zip",
            checksum: "2ddf7c1df7d758f17448b6d24f7b22079d2db2d721856931290a56ed317d7246"
        ),
    ]
)
