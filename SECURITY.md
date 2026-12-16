# Security Policy

This is a student development repository, not a production deployment.

## Reporting a vulnerability

Please do not publish passwords, access tokens, personal information, or exploitable details in a public issue. Contact the repository owner/maintainer privately through GitHub to coordinate a safe report.

## Development safety

- Never commit `.env`, passwords, tokens, private keys, or database dumps.
- Use synthetic test data only.
- Remove secrets and personal/customer data from logs before sharing.
- Keep Docker images and GitHub Actions dependencies reasonably up to date.
- Do not expose the development Odoo instance to the public internet.
