# Learning Interpreters

This repository is intended to learn about interpreter stuff alongside with
[crafting interpreters](https://craftinginterpreters.com/index.html) book.

## Requirements

The book suggests to use `Java` and `C` through challenge solving. To make the most of the book's
content, suggestions, challenges and tips will be strongly followed. A fully functional version may
require some dependencies:
- `git` program;
- `make` program;
- `Java` tools, also know as `jdk` (I'm using `openjdk17`, btw);
- a `C` compiler (I'm using system's `CC` environment variable, but it can be customized through
  `Makefile`).

## Usage

Firstly, make sure to have all required dependencies (mentioned at [requirements](#requirements)
section).

Then, you'll need to clone the project:
```sh
git clone https://github.com/nasccped/learning-interpreters && cd learning-interpreters
```

All the outputs can be built with `Makefile`s recipes, consider running just `make` to get a short
overview.

Since the `C` sources compiles to machine code, it can be directly ran by passing the executable's
path. `Java` outputs, otherwise, requires passing the `class path` since it's placed at a custom
directory (`out`). A good example of `Java` source running is:
```sh
# compiles the jlox sources into 'out/jlox/**.class' path.
make jlox

# runs the Main.class file located at the jlox (default) package on 'out' directory.
java --class-path out jlox.Main
```

## Challenges

All applicable challenges overview can be checked at [`CHALLENGES.md`](./CHALLENGES.md). Since
challenge solve follows chapter progression, implementations seems to follow _commit-history_
concept instead of _file-per-chapter_. It helps to maintain the project cleaner.
