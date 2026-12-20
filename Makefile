NIX ?= $(or $(shell command -v nix 2>/dev/null),$(firstword $(wildcard /nix/var/nix/profiles/default/bin/nix $(HOME)/.nix-profile/bin/nix /run/current-system/sw/bin/nix)),nix)
NIX_DEVELOP ?= $(NIX) develop --command
NPM := $(NIX_DEVELOP) npm
GIT_USER ?= fortierq

.DEFAULT_GOAL := help
.PHONY: help install dev build preview clean typecheck format format-check check deploy

help:
	@printf '%s\n' \
		'make install       Install dependencies from package-lock.json' \
		'make dev           Start the development server' \
		'make build         Build the production site' \
		'make preview       Serve the production build locally' \
		'make check         Run formatting, type, and build checks' \
		'make format        Format the project with Prettier' \
		'make deploy        Deploy the site to GitHub Pages'

node_modules/.package-lock.json: package-lock.json
	$(NPM) ci
	@touch $@

install:
	$(NPM) ci
	@touch node_modules/.package-lock.json

dev: node_modules/.package-lock.json
	$(NPM) run start

build: node_modules/.package-lock.json
	$(NPM) run build

preview: node_modules/.package-lock.json
	$(NPM) run serve

clean: node_modules/.package-lock.json
	$(NPM) run clear

typecheck: node_modules/.package-lock.json
	$(NPM) run typecheck

format: node_modules/.package-lock.json
	$(NPM) run format

format-check: node_modules/.package-lock.json
	$(NPM) run format:check

check: format-check typecheck build

deploy: node_modules/.package-lock.json
	GIT_USER=$(GIT_USER) $(NPM) run deploy