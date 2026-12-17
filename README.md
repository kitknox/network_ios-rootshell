# network_ios — rootshell fork

This repository is the [rootshell](https://www.rootshell.com)-maintained fork
of [holzschu/network_ios](https://github.com/holzschu/network_ios). It packages
rootshell's network command integration as a public Swift binary package for
Apple platforms. The fork is based on
[`holzschu/network_ios@6df2e8b`](https://github.com/holzschu/network_ios/commit/6df2e8b5b965d8420b946b9c0983b41588167983)
and is maintained independently; it does not automatically track later
upstream changes.

The Swift package exposes the binary product and module `network_ios`. The
framework contains entry points for `ping`, `ping6`, `nc`, `dig`, `host`,
`nslookup`, `telnet`, `whois`, `ifconfig`, and `udptunnel`.

## Supported platforms

- iOS 18 or later (arm64 device and arm64 simulator)
- Mac Catalyst 18 or later (arm64 and x86_64)
- visionOS 26 or later (arm64 device and arm64 simulator)

The framework links `ios_system.framework` at runtime. Consumers must also link
and embed a compatible ios_system build.

## Swift Package Manager

Add this repository with an exact dependency on `0.4.1`, then link the
`network_ios` product:

```swift
.package(
    url: "https://github.com/kitknox/network_ios-rootshell.git",
    exact: "0.4.1"
)
```

The package downloads the public `network_ios.xcframework.zip` release asset;
consumers do not need GitHub credentials or `.netrc` configuration.

## Building a release

The build expects a sibling `ios_system` checkout with its Apple-platform
XCFramework already built. From this repository's root, run:

```sh
swift run --package-path xcfs build
```

The command builds all supported slices and writes these ignored artifacts:

- `.build/network_ios.xcframework`
- `.build/network_ios.xcframework.zip`
- `.build/release.md`

For each release, set the versioned GitHub release URL and generated checksum in
`Package.swift`, commit and tag that manifest, and attach
`network_ios.xcframework.zip` to the matching GitHub release.

Report rootshell application problems in the
[rootshell issue tracker](https://github.com/kitknox/rootshell/issues).
