#!/bin/bash

# PortMaster Launcher Script for BBB 2002
# Big Brother Brasil 2002 - SDL2 Port
# Version: rc0 r20
# PortMaster Framework Compatible

# ============================================
# PORTMASTER METADATA
# ============================================
# Game: Big Brother Brasil 2002
# Original Platform: Windows (DirectX)
# Port: SDL2 Cross-Platform
# Genre: Simulation/Strategy
# Players: 1
# Requirements: SDL2, SDL2_mixer
# ============================================

# PortMaster environment setup
export LD_LIBRARY_PATH="/usr/lib:/lib:$LD_LIBRARY_PATH"
export SDL_AUDIODRIVER="alsa"
export SDL_VIDEODRIVER=""

# Game directory detection
if [ -z "$PORTMASTER_INSTALL_DIR" ]; then
    # Fallback if not launched via PortMaster
    SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    export PORTMASTER_INSTALL_DIR="$SCRIPT_DIR"
fi

# Configuration
GAME_NAME="bbb2002"
GAME_TITLE="Big Brother Brasil 2002"
GAME_DIR="$PORTMASTER_INSTALL_DIR"
DATA_DIR="$GAME_DIR/extracted"
CONFIG_DIR="$HOME/.config/bbb2002"
SAVE_DIR="$HOME/.local/share/bbb2002"

# Create user directories
mkdir -p "$CONFIG_DIR"
mkdir -p "$SAVE_DIR"

# ============================================
# GPTOKEYB CONTROLLER MAPPING
# ============================================
# Check if gptokeyb is available
if command -v gptokeyb &> /dev/null; then
    echo "[$GAME_NAME] Starting gptokeyb controller mapping..."
    gptokeyb "$GAME_NAME" -c "$GAME_DIR/bbb2002.gptk" &
    GPTOKEYB_PID=$!
    sleep 1
fi

# ============================================
# DISPLAY CONFIGURATION
# ============================================
# Get display resolution
if [ -n "$SDL_VIDEODRIVER" ]; then
    echo "[$GAME_NAME] Using video driver: $SDL_VIDEODRIVER"
fi

# Set performance governor for better performance
if [ -f /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor ]; then
    echo "[$GAME_NAME] Setting performance mode..."
    echo performance > /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor 2>/dev/null || true
fi

# ============================================
# GAME EXECUTION
# ============================================
echo "======================================="
echo "$GAME_TITLE"
echo "======================================="
echo "Version: rc0 r20"
echo "Port: SDL2 Cross-Platform"
echo "======================================="

# Check for data file
if [ ! -f "$DATA_DIR/BBB.DAT" ]; then
    echo "[$GAME_NAME] ERROR: BBB.DAT not found!"
    echo "[$GAME_NAME] Expected location: $DATA_DIR/BBB.DAT"
    echo "[$GAME_NAME] Please copy game data files to extracted/ directory"
    exit 1
fi

# Check for executable
if [ ! -f "$GAME_DIR/$GAME_NAME" ]; then
    echo "[$GAME_NAME] ERROR: Game executable not found!"
    echo "[$GAME_NAME] Expected: $GAME_DIR/$GAME_NAME"
    echo "[$GAME_NAME] Please compile the game first"
    exit 1
fi

# Create symbolic links for save data
ln -sf "$SAVE_DIR" "$DATA_DIR/saves" 2>/dev/null || true

# ============================================
# LAUNCH GAME
# ============================================
cd "$GAME_DIR"

echo "[$GAME_NAME] Launching game..."
echo "[$GAME_NAME] Data directory: $DATA_DIR"
echo "[$GAME_NAME] Save directory: $SAVE_DIR"

# Run game with data path
if [ -x "$GAME_DIR/$GAME_NAME" ]; then
    ./$GAME_NAME "$DATA_DIR/BBB.DAT"
    GAME_EXIT_CODE=$?
else
    echo "[$GAME_NAME] ERROR: Game executable is not executable!"
    GAME_EXIT_CODE=1
fi

# ============================================
# CLEANUP
# ============================================
# Restore original CPU governor
if [ -f /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor ]; then
    echo "[$GAME_NAME] Restoring CPU governor..."
    echo ondemand > /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor 2>/dev/null || true
fi

# Stop gptokeyb if running
if [ -n "$GPTOKEYB_PID" ]; then
    echo "[$GAME_NAME] Stopping gptokeyb..."
    kill $GPTOKEYB_PID 2>/dev/null || true
fi

echo "[$GAME_NAME] Game exited with code: $GAME_EXIT_CODE"
exit $GAME_EXIT_CODE
