# Releasing rectangle-packer

Use an annotated tag such as `2.3.0` without a leading `v`. **Publishing
the GitHub Release triggers the PyPI upload.** Pull requests and pushes to
`master` build and test distributions. Pushing a tag alone does not publish.

## 1. Prepare the candidate

Start from green `master`. Update `__version__` in `rpack/__init__.py`
and add an undated entry in `doc/changelog.rst`. Check the examples in
both READMEs and the Python and platform support in the package metadata
and wheel workflow. Follow the source setup in [README.rst](README.rst).

```sh
make test
make build
make doc SPHINXOPTS="-W --keep-going"
make -C doc doctest
python3 -m doctest README.rst
```

Check the source archive, including tests and native sources. Run
`make benchmark-smoke` with Matplotlib installed if preparing a benchmark
campaign. Merge the preparation PR after CI and Read the Docs pass.

## 2. Freeze the code for benchmarking

Record the merge SHA and previous release tag. Export both libraries with
the candidate's harness from a clean checkout. Record library fingerprints
from each export's `benchmark-source.json`. Open a benchmark issue with
these revisions, the hardware, datasets, timing protocol and deliverables.
See [issue #70](https://github.com/Penlect/rectangle-packer/issues/70)
for an example. Keep the release undated and untagged.

## 3. Measure

Run the campaigns on the designated machine. Use the same toolchain,
CPU and inputs for both builds. Submit a documentation PR with reviewed
public evidence. Keep private logs out of Git and preserve previous reports.

## 4. Review the evidence

Verify fingerprints, reproduce the headline figures from the raw records,
and check layouts, failures and regressions. Build the docs and check links
and figures. After merging, compare the release tree to the frozen candidate.
If the measured code or build changed, resolve the discrepancy before using
the results.

## 5. Tag and publish

Date the changelog and finalize the notes. Wait for CI on the exact release
commit. Verify the source install, wheel matrix, docs and a clean checkout.
The example uses `origin` for the upstream repository. Check the remote
and prepare a release notes file outside the checkout first.

```sh
set -eu
git fetch origin master --tags
test -z "$(git status --porcelain)"
test "$(git rev-parse HEAD)" = "$(git rev-parse origin/master)"
test -s ../release-notes.md
version=$(python3 -c 'import rpack; print(rpack.__version__)')
git tag -a "$version" -m "Release $version" HEAD
git push origin "refs/tags/$version"
gh release create "$version" --repo Penlect/rectangle-packer --verify-tag \
    --title "$version" --notes-file ../release-notes.md
```

Monitor the release workflow through the upload job. Verify the PyPI file
list and checksums against CI, check the source against the measured code
and run the tests against a fresh PyPI install outside the checkout.
