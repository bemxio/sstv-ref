# Specification: Automated GitHub Pages Deployment

## Overview
Automate the compilation of the SSTV Web Suite to WebAssembly and deploy the resulting static assets to GitHub Pages using GitHub Actions. This ensures that the web version is always up-to-date with the latest C codebase.

## Functional Requirements
- **Automated Build:** On every push to the `main` branch, a GitHub Action will trigger.
- **WASM Compilation:** The Action will use the Emscripten toolchain to run `make wasm`.
- **Static Asset Deployment:** The contents of the `web/` directory (HTML, CSS, JS, and the freshly built WASM) will be deployed to GitHub Pages.
- **GitHub Actions (v2) Integration:** Use the modern `actions/deploy-pages` mechanism, which doesn't require a separate `gh-pages` branch.

## Technical Requirements
- **Emscripten Setup:** Use `mymindstorm/setup-emsdk` or similar Action to provide the `emcc` compiler.
- **Workflow Configuration:** Create `.github/workflows/deploy.yml`.
- **Permissions:** Ensure the workflow has `pages: write` and `id-token: write` permissions.

## Acceptance Criteria
- [ ] Pushing to `main` triggers a successful build and deployment.
- [ ] The web suite is accessible at `https://<username>.github.io/sstv-ref/`.
- [ ] The WASM file is served with the correct MIME type (automatically handled by GitHub Pages).
- [ ] The UI loads and functions correctly in the live environment.
