/* progress: three Meters 220 wide with markers at 0.5 and 0.8 (0.2; 0.65; 0.92 alarming), a
 * labeled Meter 360 wide, two ProgressBars 340 wide (0.4; indeterminate) and four Spinners
 * (spec/components/feedback.md). (qt/gallery/sections/progress.qml) */
#include "gallery.h"

static GtkWidget *
meter (double value, gboolean alarming)
{
  GtkWidget *m = sigmaos_meter_new (value);
  sigmaos_meter_set_alarming (SIGMAOS_METER (m), alarming);
  sigmaos_meter_add_marker (SIGMAOS_METER (m), 0.5);
  sigmaos_meter_add_marker (SIGMAOS_METER (m), 0.8);
  return gallery_width (m, 220);
}

static GtkWidget *
spinner (const char *size, gboolean pulse)
{
  GtkWidget *s = sigmaos_spinner_new ();
  if (size)
    sigmaos_spinner_set_size (SIGMAOS_SPINNER (s), size);
  sigmaos_spinner_set_pulse (SIGMAOS_SPINNER (s), pulse);
  return s;
}

GtkWidget *
gallery_section_progress (void)
{
  GtkWidget *section = gallery_section ("Progress");

  GtkWidget *row = gallery_row ("huge");
  gallery_add (row, meter (0.2, FALSE));
  gallery_add (row, meter (0.65, FALSE));
  gallery_add (row, meter (0.92, TRUE));
  gallery_add (section, row);

  GtkWidget *battery = sigmaos_meter_new (0.65);
  sigmaos_meter_set_label (SIGMAOS_METER (battery), "Battery");
  sigmaos_meter_set_value_text (SIGMAOS_METER (battery), "65%");
  gallery_add (section, gallery_width (battery, 360));

  row = gallery_row ("huge");
  gallery_add (row, gallery_width (sigmaos_progress_bar_new (0.4), 340));
  gallery_add (row, gallery_width (sigmaos_progress_bar_new_indeterminate (), 340));
  gallery_add (section, row);

  row = gallery_row ("huge");
  gallery_add (row, spinner (NULL, FALSE));
  gallery_add (row, spinner ("iconLarge", FALSE));
  gallery_add (row, spinner (NULL, TRUE));
  gallery_add (row, spinner ("iconLarge", TRUE));
  gallery_add (section, row);
  return section;
}
