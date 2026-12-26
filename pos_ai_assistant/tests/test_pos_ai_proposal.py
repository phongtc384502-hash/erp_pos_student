from odoo.tests import TransactionCase


class TestPosAiProposal(TransactionCase):
    """Starter tests for the POS AI proposal model."""

    def test_proposal_defaults_to_draft(self):
        proposal = self.env["pos.ai.proposal"].create({"name": "Test proposal"})
        self.assertEqual(proposal.state, "draft")

    def test_proposal_company_default(self):
        proposal = self.env["pos.ai.proposal"].create({"name": "Company test"})
        self.assertEqual(proposal.company_id, self.env.company)
