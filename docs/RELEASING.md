# Making a release

1. Change [RELEASE_NOTES.md](RELEASE_NOTES.md), and `pkgver` in both files `packaging/arch/*/PKGBUILD`, in a pull request. The checksum of the release PKGBUILD
   becomes `SKIP` for the moment. Merge it with a green CI.
2. Set the tag on `main` and push it: `git tag -a v1.2.3 -m v1.2.3 && git push origin v1.2.3`. `packages.yml` builds the packages, tests them and makes a draft
   of the release.
3. Download the files of the draft and start them with the game. Then publish it: `gh release edit v1.2.3 --draft=false --latest`.
4. The archive of the source now has a checksum: `updpkgsums` in `packaging/arch/island2-pc-sdl` writes it into the PKGBUILD. Build it with `makepkg -f`, and
   merge that change, too. `packaging/arch/island2-pc-sdl-git` needs nothing.
