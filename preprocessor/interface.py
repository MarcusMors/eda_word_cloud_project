import locale

# Import the necessary constants from dialog
from dialog import Dialog

locale.setlocale(locale.LC_ALL, '')

# Uses system 'dialog' binary
d = Dialog(dialog="dialog") 


def input_box_oknew(title, msg, default="1"):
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


def input_box_oknew_extra2(title, msg, default="1", extra2_label="Extra"):
    """
    Shows an input box with 4 buttons: OK, OK & New, Extra 2, Cancel.
    Returns:
        ("ok", value)
        ("oknew", value)
        ("extra2", value)
        ("cancel", None)
    """
    code, value = d.inputbox(
        msg,
        title=title,
        init=default,
        extra_button=True,
        extra_label="OK & New",
        extra_button2=True, # Added the second extra button
        extra_label2=extra2_label,
        cancel_label="Cancel"
    )

    if code == d.OK:
        return ("ok", value)
    elif code == d.EXTRA:
        return ("oknew", value)
    elif code == d.EXTRA2: # Handle the d.EXTRA2 constant
        return ("extra2", value)
    else:
        return ("cancel", None)


def run_interface(process_docs, process_topk, send_new_t):
    """
    Runs the interface loop.
    
    process_docs(n) is called when the user inputs number of documents.
    process_topk(k) is called when the user inputs top K words to extract.
    send_new_t(T) is called when the user inputs a new T value.
    """

    while True:

        # -----------------------------
        # 1) Number of Documents
        # -----------------------------
        op, n_value = input_box_oknew(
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
        while True: # New inner loop for Top K Words

            op, k_value = input_box_oknew_extra2(
                title="Top K Words",
                msg="How many top words do you want to extract?",
                default="1",
                extra2_label="Change T" # Label for the new button
            )

            if op == "cancel":
                break # Exit inner loop, continue to outer loop (Number of Documents)

            if op == "extra2":
                # Show the second input box for 'T'
                t_op, t_value = input_box_oknew(
                    title="Change T",
                    msg="Insert new T value (5-300):",
                    default="5" # Default T value
                )
                
                # We only care about "ok" and "oknew" for T, 
                # as both execute the function and return to Top K Words interface.
                if t_op in ("ok", "oknew"):
                    try:
                        T = int(t_value)
                        if 5 <= T <= 300: # Simple validation for the domain
                             send_new_t(T)
                        else:
                             d.msgbox("T must be an integer between 5 and 300.")
                    except ValueError:
                        d.msgbox("Invalid number for T. Please enter an integer.")
                
                # After Extra2/Change T is handled, return to the Top K Words prompt
                continue

            # Handle OK and OK & New for Top K Words
            try:
                k = int(k_value)
            except ValueError:
                d.msgbox("Invalid number. Please enter an integer.")
                continue

            process_topk(k)

            # OK & New → restart inner loop immediately
            if op == "oknew":
                continue

            # If op is "ok" (standard OK), break the inner loop and continue to the start of the outer loop
            break