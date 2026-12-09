# Publishing mods to the F11 browser

F11 → Mods → Online mods opens the catalog with Search focused. On a controller, move up from the first installed package to Online mods, then press A. In the catalog, move up from Search to **Repositories** to manage sources and refresh the list. The D-pad moves focus, A selects, and B returns to the previous page. The category and sort controls open menus. Search and repository entry accept a keyboard, paste, or the on-screen controller keyboard.

## First public test

The client’s default URL is `https://echoeclipsewolf.github.io/viblivion-mods/catalog.json`. It is a static GitHub Pages file. The starter kit uses two branches of the same public repository so one person can exercise all three source choices.

1. On GitHub create a **public** repository named **EchoEclipseWolf/viblivion-mods**. Initialize it with a README to create `main`.
2. In `main`, upload the **contents** of the starter kit’s `main/` directory. The repository root should contain `catalog.json`, `mod-source.json`, and `art/`. Preserve the filenames and directory structure.
3. Create a branch named `dev` from `main`. On that branch upload the **contents** of the kit’s `dev/` directory, replacing `mod-source.json` and adding its artwork. The client reads the author feed from that branch.
4. Create and publish a release with the **tag** `browser-stable`. Attach all six ZIPs from `releases/browser-stable/` as individual release assets. Create and publish a second release with the **tag** `browser-preview`, targeting `dev`, and attach `releases/browser-preview/strength-capacity-0.9.zip`. The tag and asset filenames must match the feed. Upload the generated ZIPs directly so their sizes and hashes stay valid. [GitHub release instructions](https://docs.github.com/en/repositories/releasing-projects-on-github/managing-releases-in-a-repository)
5. In repository **Settings → Pages → Build and deployment**, choose **Deploy from a branch**, then **main** and **/(root)**. Save and wait for the Pages deployment to finish. Open the catalog URL above and check that it returns JSON. [GitHub Pages publishing instructions](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

| Test | What to do in F11 | Expected result |
| --- | --- | --- |
| Community list | Open Online mods. To refresh manually, select Repositories → Refresh catalog, then Back to mods | Five cards, including Spell Magicka Discount, Script Activity and Actor Inspector. Open Strength and select Install. |
| Extend the list | Open Repositories → Add GitHub repository and enter `EchoEclipseWolf/viblivion-mods#dev`. Return to the catalog | Path Edge Probe appears alongside the community packages. Strength retains its current source. |
| Override one mod | Open Strength. Select the `#dev · v0.9` alternative, then **Use this source**. Return to the Mods tab | The installed mod page has a **Strength multiplier (preview)** control. The lower version is deliberate. |
| Replace the community list | In Repositories turn **Community catalog** off and return to the catalog | Only the added repository’s Strength and Path Edge Probe listings appear. Installed packages continue to load. |
| Return to stable | Enable Community catalog again. In Strength’s detail page select `#main · v1.0`, then **Use this source**. Return to the Mods tab | Strength shows its original control and version. The manually installed copy, if any, is preserved on disk. |

You can keep browsing during a download. When it finishes, the host loads the package and refreshes the installed Mods list. Return from Online mods to see its status and settings in the same F11 session. Pending edits to other mods are preserved. The host resolves dependencies and honors saved enable settings. A running mod can switch builds live when it supports reload, its service requirements match, and no active mod depends on it. Updates to a shared framework or a startup-only module take effect at the next launch. Removing a repository changes discovery and future update availability. A previous successful feed is available offline, with an error message when a refresh fails.

## Publish a separate author repository

Put `mod-source.json` at the root of a public GitHub repository. Make a release in **that same repository** and attach a ZIP with `mod.ini` at its root. Include the same package files you would place under `native-mods/<folder>/`, including the platform library for a C++ mod or `res/main.luau` for a Luau mod. The ID and version in `mod.ini` must match the feed. Versions use the host’s `major.minor` format. ZIP filenames must use printable ASCII, with forward slash directory separators.

The generated `main/mod-source.json` is a working example. A feed has `schema: 1` and a `mods` array. Each listing has `id`, `name`, `version` and `files`. Use `author`, `category`, `summary` and `description` for the card and detail page. Separate paragraphs with blank lines, use `## Heading` for subsections and `- item` for bullets. Use ISO dates for `published` and `updated`. An optional numeric `downloads` supplies a publisher-maintained count. Featured order follows the catalog and author feed order. There is no analytics service.

Use repository-relative `icon` and `banner` paths to PNGs in the same branch. A square icon and a wide banner around 3:1 fit the reference layout. Images may be up to 2,048 pixels per side and 4 MiB each. Give updated artwork a new filename or change the listing’s version or update date.

The `files` keys are `any` for portable packages and `windows-x64`, `linux-x64`, `linux-arm64`, `macos-x64` or `macos-arm64` for platform builds. An exact match takes precedence over `any`. Each file entry specifies the release `tag`, `asset` filename, exact compressed `bytes`, and lowercase `sha256`. On PowerShell, `(Get-Item .\package.zip).Length` gives the size and `(Get-FileHash .\package.zip -Algorithm SHA256).Hash.ToLowerInvariant()` gives the digest. For updates, publish a new release asset and then update the feed. Native packages run with the game’s permissions. The repository and branch are shown on the detail page before installation.

To join the community list, submit a pull request adding a row to its `catalog.json` sources array. Each row gives a `repo`, a `ref`, and the specific package `ids` the community catalog should show. After inclusion, an author can publish new versions by updating their own feed. Players can also add `owner/repo`, `owner/repo#branch`, a public GitHub repository URL, or a GitHub branch URL directly. Omitting the branch follows the default branch.

## Generate a fresh kit

From the game source root, run `python toolchain/mod_catalog_demo.py dist/mod-browser-github`. Supply `--strength-banner <png>` and `--grid-banner <png>` to include your own screenshots. `--repo owner/repository` changes the example catalog entries. An additional author repository can use any public name. Changing the default community Pages address for a game distribution requires changing `catalogUrl` in `src/NativeMods/Catalog/Catalog.cpp`.

## Local storage and verification

The game keeps subscriptions and per-package receipts in `mod-catalog/state.json` next to the executable. Successful feeds and images are cached separately. The installer checks the downloaded size, SHA-256, archive paths, expanded size, and manifest identity before selecting a package. New downloads use the last component of their package ID, for example `mod-catalog/packages/strength-capacity/`. The base is capped at 28 characters. A number such as `-2` distinguishes another copy or a name collision. The receipt records the folder and the full SHA-256. Switching sources preserves the previous package and the manually installed directory.

The `online_mod_catalog` CTest uses the published ZIP format and exercises the production installer and host discovery. The test uses local transport fixtures so an outage or an unpublished repository cannot affect the regression result. The separate `catalog_probe --https` check uses the production HTTPS transport with a public GitHub file and a redirected GitHub Release asset whose digest is pinned.
