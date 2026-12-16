# ERP POS Student module

Odoo 19 custom add-on for the POS Development Team.

## Current status
This is the initial installable module scaffold. Business features are intentionally not implemented yet; they will be delivered through Jira tasks and corresponding GitHub Issues.

## Planned areas
- POS session and cart enhancements
- Payment validation and duplicate-payment prevention
- Returns, refunds, and cash closing
- Local/offline AI product recommendation
- Local/offline AI product summary
- Inventory, Sales, and Accounting integration

## Installation
The repository Docker Compose setup mounts addons/ into Odoo at /mnt/extra-addons. In Odoo, update the Apps list, search for ERP POS Student, and install it after its dependencies are available.
