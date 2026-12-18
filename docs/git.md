# Working with Git

The extracted repository contains the full history of this teaching release and its imported baseline. No account, credentials or remote are configured. The commits use a project attribution and a reserved example email address.

## Inspect and practice

Run these commands from the extracted root.

```sh
git status --short --branch
git log --oneline --decorate
git diff --stat v1.1.0 v1.5.0
git switch -c exercise/interval-boundaries
```

After adding a boundary case in the interval test, run the checks before committing. Set your own Git name and email locally if needed.

```sh
./modules/18_interval/test.sh
./modules/18_interval/lint.sh
git add tests/test_interval.c
git diff --cached
git commit -m "Test interval queries at equal endpoints"
```

## Optional GitHub publication

Create an empty repository under your account first. Replace YOUR_ACCOUNT with its owner. Review the tracked files before pushing. Publish from main after merging the changes you want to share.

```sh
git switch main
git remote add origin https://github.com/YOUR_ACCOUNT/Advance_data_structure_with_c.git
git push -u origin main
git push origin v1.1.0 v1.2.0 v1.3.0 v1.3.1 v1.4.0 v1.5.0
```

The development environment, build artifacts and local installation are ignored. A standard GitHub source ZIP omits history. Clone the repository to obtain the commits and tags after publication.
