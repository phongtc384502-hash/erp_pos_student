# POS AI Assistant (Odoo 19)

Starter addon structure for the Odoo POS project. This is a scaffold, not a completed feature implementation.

## Contents

- `models/pos_ai_proposal.py`: proposal record with state, source reference, snapshot, model version and idempotency key placeholders.
- `security/`: starter access-control entries; review group policy and extend the initial allowed-company record rule with POS/session boundaries before production.
- `views/`: basic proposal list/form and manager menu.
- `static/src/js/`: POS frontend entry point for the UI integration.
- `tests/`: starter transaction test.

## Install

1. Add the repository/addon parent directory to Odoo's `addons_path`.
2. Update the Apps list.
3. Install **POS AI Assistant**.

## Before production

- Define and enforce record rules and company/session boundaries.
- Implement snapshot/version conflict checks and idempotent apply operations.
- Add asynchronous job processing, retries and safe fallback behavior.
- Integrate the locally hosted AI models through a validated service boundary; do not expose model credentials to the browser.
- Add POS frontend components/services and end-to-end tests for the agreed business flows.
- Validate the manifest asset bundle and view/menu XML against the exact Odoo 19 deployment.
