from odoo.tests import TransactionCase


class TestPosAiProposal(TransactionCase):
    """Starter tests for the POS AI proposal model."""

    def test_proposal_defaults_to_draft(self):
        proposal = self.env["pos.ai.proposal"].create({"name": "Test proposal"})
        self.assertEqual(proposal.state, "draft")
