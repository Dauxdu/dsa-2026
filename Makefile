SHELL := /usr/bin/env bash
.SHELLFLAGS := -euo pipefail -c
.DELETE_ON_ERROR:
.DEFAULT_GOAL := help

BUILD_DIR ?= build/lab03-release
CXX ?= g++
PYTHON ?= python3
REPORT_DIR := lab/lab_03/report
LAB_BINARY := $(BUILD_DIR)/lab/lab_03/lab_03
RESULTS := $(REPORT_DIR)/results.jsonl
VENV_PYTHON := .venv/bin/python

.PHONY: help setup run plots all

help: ## Show available commands.
	@awk 'BEGIN { FS = ":.*## " } /^[a-z-]+:.*## / { printf "%-10s %s\n", $$1, $$2 }' Makefile

setup: ## Build the lab and install the plotting dependencies.
	cmake -S . -B "$(BUILD_DIR)" -G Ninja -DCMAKE_CXX_COMPILER="$(CXX)" -DCMAKE_BUILD_TYPE=Release
	cmake --build "$(BUILD_DIR)" --target lab_03
	test -x "$(VENV_PYTHON)" || "$(PYTHON)" -m venv .venv
	"$(VENV_PYTHON)" -m pip install -r requirements.txt

run: ## Run the built lab and save the measurements.
	@test -x "$(LAB_BINARY)" || { printf '%s\n' 'Lab executable is missing. Run make setup.' >&2; exit 1; }
	mkdir -p "$(REPORT_DIR)"
	temporary=$$(mktemp "$(REPORT_DIR)/.results.XXXXXX"); \
	trap 'rm -f -- "$$temporary"' EXIT; \
	"$(LAB_BINARY)" > "$$temporary"; \
	mv -f -- "$$temporary" "$(RESULTS)"

plots: ## Draw the graphs from the saved measurements.
	@test -x "$(VENV_PYTHON)" || { printf '%s\n' 'Python environment is missing. Run make setup.' >&2; exit 1; }
	@test -f "$(RESULTS)" || { printf '%s\n' 'Measurements are missing. Run make run.' >&2; exit 1; }
	MPLCONFIGDIR="$(abspath .venv)/matplotlib" "$(VENV_PYTHON)" lab/lab_03/plot_results.py "$(REPORT_DIR)"

all: ## Run setup, run, and plots in order.
	$(MAKE) setup
	$(MAKE) run
	$(MAKE) plots
