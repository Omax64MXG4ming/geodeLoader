<p align="center">
	<img src="/title.png" />
	<h3 align="center">
		<a href="https://geode-sdk.org">Home page</a>
	</h3>
</p>

<p align="center"><b>Geode</b> is a <a href="https://store.steampowered.com/app/322170/Geometry_Dash/">Geometry Dash</a> <b>mod loader</b> and <b>modding SDK</b> with a modern approach towards mod development.</p> 

### this is for Neo PS Launcher for Fix Mods Download fix
* Obviously Is Modified Geode Loader Mod Internal .so for Android only
* and Changed classes.dex values, for distinct Loader .so get
yep 🦈🍤
and Includes Support
# Get Real [Geode SDK Loader](https://github.com/geode-sdk/geode/releases)
## Why Geode?

Unlike previous mod loaders, which merely inject the DLLs and let devs handle the rest, Geode aims to be a more comprehensive project that provides all the tools needed for creating mods in one package.

Geode's goal is to solve **mod incompatibility** - to ensure that mods work together without buttons getting misplaced or hooks mysteriously disappearing.

## "Hello World!" Example

Here's a **Hello World** mod in Geode:

```cpp
#include <Geode/Bindings.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MenuLayer) {
	void onNews(CCObject*) {
		FLAlertLayer::create(
			"Geode",
			"Hello World from my Custom Mod!",
			"OK"
		)->show();
	}
};
```

This code modifies what happens when the "News" button is clicked on the home scene in Geometry Dash, showing a custom popup.

## Geode Documentation

Detailed documentation, tutorials, and installation instructions on using Geode can be found [here](https://docs.geode-sdk.org).

New to modding GD? Geode's documentation also comes with a handy [tutorial book](https://docs.geode-sdk.org/#/handbook/chap0) that explains all the basics of GD modding!

## Geode Contribution

You can contribute to Geode by opening a [Pull Request](https://github.com/geode-sdk/geode/pulls)! Please follow the contribution guidelines.

## Geode Questions, help, etc.

If you have any further questions, need help, or just want to share your love for catgirls, be sure to join [our Discord server](https://discord.gg/9e43WMKzhp)!

# Neo PS API BackEnd for Releases
```php
    if ($prerelease) {

        // Nightly release
        $release = githubRequest(
            '/repos/' . GITHUB_OWNER . '/' . GITHUB_REPO .
            '/releases/tags/nightly'
        );

        if (
            !isset($release['tag_name']) ||
            $release['tag_name'] !== 'nightly' ||
            !empty($release['draft'])
        ) {
            apiError('Missing nightly release', 404);
        }

        $tag = 'nightly';

        // Get version from repository VERSION
        $version = getRepositoryVersion($tag);

    } else {

        // Latest stable release
        $release = githubRequest(
            '/repos/' . GITHUB_OWNER . '/' . GITHUB_REPO .
            '/releases/latest'
        );

        if (
            !isset($release['tag_name']) ||
            !empty($release['prerelease']) ||
            !empty($release['draft'])
        ) {
            apiError('Missing stable release', 404);
        }

        $tag = $release['tag_name'];

        $version = preg_replace('/^v/i', '', $tag);

        if (!is_string($version) || $version === '') {
            apiError('Invalid stable version', 502);
        }
    }
```
