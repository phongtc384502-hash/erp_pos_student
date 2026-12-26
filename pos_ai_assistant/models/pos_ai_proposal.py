from odoo import fields, models


class PosAiProposal(models.Model):
    _name = "pos.ai.proposal"
    _description = "POS AI Proposal"
    _inherit = ["mail.thread", "mail.activity.mixin"]
    _order = "create_date desc, id desc"

    name = fields.Char(required=True, tracking=True)
    state = fields.Selection(
        [
            ("draft", "Draft"),
            ("proposed", "Proposed"),
            ("approved", "Approved"),
            ("rejected", "Rejected"),
            ("applied", "Applied"),
        ],
        default="draft",
        required=True,
        tracking=True,
    )
    company_id = fields.Many2one("res.company", required=True, default=lambda self: self.env.company, index=True)
    pos_config_id = fields.Many2one("pos.config", string="Point of Sale", index=True)
    source_model = fields.Char(help="Model targeted by the proposal.")
    source_res_id = fields.Integer(help="Record ID targeted by the proposal.")
    snapshot_json = fields.Json(help="Input snapshot used to produce this proposal.")
    proposal_json = fields.Json(help="Structured AI proposal payload.")
    model_version = fields.Char(help="Version of the AI model that generated this proposal.")
    idempotency_key = fields.Char(index=True, copy=False)
