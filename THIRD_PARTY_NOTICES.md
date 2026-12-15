# Third-party notices and licensing boundaries

This repository is an independent Android porting effort. It is not an official LeviMC/LeviLamina or Mojang/Microsoft project.

## LeviLamina

Upstream source: https://github.com/LiteLDev/LeviLamina

The upstream README states that its non-closed-source parts are licensed under LGPL-3.0 and points to its COPYING and COPYING.LESSER files. Any upstream code copied or modified into this repository must retain the applicable copyright notices and comply with the exact upstream license and usage terms. Do not assume every upstream asset or component is covered by the same license.

## Android PreLoader

Android source reference: https://github.com/LiteLDev/preloader-android

The reviewed repository tree does not show a root license file. The separate PreLoader release repository points users to a LeviMC closed-source EULA. This project therefore treats Android PreLoader as an external integration target and reference only. Its source, prebuilt libraries and implementation files are not vendored here.

Before redistributing or linking any PreLoader component, verify the current license and obtain permission where required. A public GitHub repository is not, by itself, a grant of redistribution rights.

## Project code

No project-wide license is declared yet. The initial scaffold is intentionally small while upstream licensing and the exact boundary between original Android glue and derivative LeviLamina code are reviewed. Add a project license before accepting outside contributions or distributing source packages.
