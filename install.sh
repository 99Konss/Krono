#!/usr/bin/env bash

# 1. Compile the latest binary
echo "Compiling Krono..."
gcc main.c -o krono

# 2. Ensure the local bin folder exists
mkdir -p "$HOME/.local/bin"

# 3. Move the binary into place
mv batmon "$HOME/.local/bin/"

# 4. Check if ~/.local/bin is already in the PATH
if [[ ":$PATH:" != *":$HOME/.local/bin:"* ]]; then
    echo "~/.local/bin is not in your PATH."
    read -p "Would you like to add it to your shell configuration? (y/n): " choice

    if [[ "$choice" == [Yy]* ]]; then
        # Detect the current shell configuration file
        SHELL_RC="$HOME/.bashrc"
        [[ "$SHELL" == */zsh ]] && SHELL_RC="$HOME/.zshrc"

        echo 'export PATH="$HOME/.local/bin:$PATH"' >> "$SHELL_RC"
        echo "Added to $SHELL_RC. Please run 'source $SHELL_RC' or restart your terminal."
    fi
else
    echo "batmon successfully installed to ~/.local/bin!"
fi
