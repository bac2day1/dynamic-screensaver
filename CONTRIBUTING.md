# Contributing to Kairo Junction

For a big change, [open a feature request](https://github.com/bac2day1/dynamic-screensaver/issues/new/choose) first. Describe what someone watching the city would see.

1. Fork the repository, branch from `main` and follow the [Windows build instructions](README.md#build-and-run).
2. Keep the change focused. Update the [guide](Kairo%20Junction%20-%20Guide.md) if the controls or behavior change.
3. Build and run the screensaver. The graphics driver compiles shaders at launch, so a successful C++ build alone doesn't check them.
4. For a visual change, compare the same [capture time and camera](Kairo%20Junction%20-%20Guide.md#source-and-captures) before and after. For streaming changes, check browser playback and host controls.
5. Open a pull request with the change, how you verified it and any limitations.

Keep generated binaries, installed dependencies and personal information out of commits. Crop out private links and invitation QR codes before sharing screenshots. [Report security issues privately](SECURITY.md).

Submit only work you can share under [AGPL-3.0-only](LICENSE). Identify the source and license of any third-party material.
