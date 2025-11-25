# interface.py
import locale

from dialog import Dialog

locale.setlocale(locale.LC_ALL, '')

d = Dialog(dialog="dialog")   # Uses system 'dialog' binary


def range_box(title, msg, default="1"):
    """
    Shows an input box with 3 buttons: OK, OK & New, Cancel.
    Returns:
        ("ok", value)
        ("oknew", value)
        ("cancel", None)
    """
    code, value = d.inputbox(
        msg,
        title=title,
        init=default,
        extra_button=True,
        extra_label="OK & New",
        cancel_label="Cancel"
    )

    if code == d.OK:
        return ("ok", value)
    elif code == d.EXTRA:
        return ("oknew", value)
    else:
        return ("cancel", None)


def run_interface(process_docs, process_topk):
    """
    Runs the interface loop.
    
    process_docs(n) is called when the user inputs number of documents.
    process_topk(k) is called when the user inputs top K words to extract.
    """

    while True:

        # -----------------------------
        # 1) Number of Documents
        # -----------------------------
        op, n_value = range_box(
            title="Insert Documents",
            msg="How many documents do you want to insert?",
            default="1"
        )

        if op == "cancel":
            break

        try:
            n = int(n_value)
        except ValueError:
            d.msgbox("Invalid number. Please enter an integer.")
            continue

        process_docs(n)

        # OK & New → restart loop immediately
        if op == "oknew":
            continue

        # -----------------------------
        # 2) Top K Words
        # -----------------------------
        op, k_value = range_box(
            title="Top K Words",
            msg="How many top words do you want to extract?",
            default="1"
        )

        if op == "cancel":
            break

        try:
            k = int(k_value)
        except ValueError:
            d.msgbox("Invalid number. Please enter an integer.")
            continue

        process_topk(k)
