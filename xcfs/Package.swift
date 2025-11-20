// swift-tools-version:5.3
import PackageDescription

_ = Package(
    name: "xcfs",
    platforms: [.macOS("11")],
    dependencies: [
        .package(url: "https://github.com/blinksh/FMake", from: "0.0.18")
    ],
    
    targets: [
        .binaryTarget(
            name: "ios_system",
            path: "../../ios_system/.build/ios_system/ios_system.xcframework"
        ),
        .target(
            name: "build",
            dependencies: ["FMake"]
        ),
    ]
)
