# Res-O Center Filter

Res-O Center Filter is a mono LV2 plugin for MOD devices.

It has two controls:

- **Filter**: center is flat. Turning left creates a low-pass filter with progressively lower cutoff. Turning right creates a high-pass filter with progressively higher cutoff.
- **Resonance**: controls filter Q from gentle to strong resonance.

The DSP is implemented with a topology-preserving state-variable filter. The plugin is intentionally minimal and does not include a custom UI.

## Project layout

```text
plugin/
  Plugin.cpp
  DistrhoPluginInfo.h
  Makefile
lv2/
  manifest.ttl
  plugin.ttl
recipe/
  res-o-center-filter.mk
```

## Build through MOD Online Builder

Push this repository to GitHub first. The recipe already points at:

```makefile
RES_O_CENTER_FILTER_SITE = https://github.com/franconassis/res-o-center-filter.git
```

Then upload this file to the MOD Buildroot builder:

```text
recipe/res-o-center-filter.mk
```

## Reproducible builds

During active development, this recipe tracks `main`:

```makefile
RES_O_CENTER_FILTER_VERSION = main
```

For reproducible builds, replace `main` with a specific commit SHA after pushing.

## License

MIT
