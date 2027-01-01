# Contributing to mempeek

Thank you for considering contributing to **mempeek**! We welcome bug reports, performance improvements, and cross-platform enhancements.

## Development Workflow

1. **Fork** the repository and create your branch from `main`:

    git checkout -b feat/your-feature-name

2. **Code Style:**
   - **C11:** Follow standard K&R / Linux kernel formatting with zero compiler warnings (`-Wall -Wextra -Werror`).
   - **Rust:** Run `cargo fmt` and `cargo clippy` before submitting.
3. **Test your changes** locally using `make` and `cargo test`.
4. **Commit** using [Conventional Commits](https://conventionalcommits.org) (e.g., `feat:`, `fix:`, `docs:`).
5. Open a **Pull Request** with a clear description of your changes.

## Reporting Bugs

Please open an issue including your OS version, compiler version (`gcc --version` or `rustc --version`), and steps to reproduce.
