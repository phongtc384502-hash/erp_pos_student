{
    "name": "POS AI Assistant",
    "summary": "AI-assisted workflows for Odoo Point of Sale",
    "version": "19.0.1.0.0",
    "category": "Sales/Point of Sale",
    "license": "LGPL-3",
    "depends": ["point_of_sale", "account", "mail"],
    "data": [
        "security/ir.model.access.csv",
        "security/pos_ai_rules.xml",
        "views/pos_ai_proposal_views.xml",
    ],
    "assets": {
        "point_of_sale._assets_pos": [
            "pos_ai_assistant/static/src/js/pos_ai_entry.js",
        ],
    },
    "installable": True,
    "application": False,
}
