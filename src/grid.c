/*
 * This file is part of YAD.
 *
 * YAD is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * YAD is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with YAD. If not, see <http://www.gnu.org/licenses/>.
 *
 * Copyright (C) 2026, Victor Ananjevsky <victor@sanana.kiev.ua>
 */

#include "yad.h"

static gboolean
cell_clicked (GtkWidget *w, GdkEventButton *ev, gpointer d)
{
  if (ev->button == 1)
    {
      run_command_async ((gchar *) d);
      return TRUE;
    }

  return FALSE;
}

GtkWidget *
grid_create_widget (GtkWidget * dlg)
{
  GtkWidget *grid;
  guint r, c;
  guint cnum;
  gboolean has_cb;

  if (options.grid_data.rows == 0 || options.grid_data.cols == 0)
    return NULL;

  cnum = g_slist_length (options.grid_data.cells);

  has_cb = (options.extra_data != NULL);

  grid = gtk_grid_new ();
  gtk_grid_set_row_spacing (GTK_GRID (grid), options.grid_data.spacing);
  gtk_grid_set_column_spacing (GTK_GRID (grid), options.grid_data.spacing);

  gtk_grid_set_row_homogeneous (GTK_GRID (grid), options.common_data.homogeneous);
  gtk_grid_set_column_homogeneous (GTK_GRID (grid), options.common_data.homogeneous);

  for (r = 0; r < options.grid_data.rows; r++)
    {
      for (c = 0; c < options.grid_data.cols; c++)
        {
          YadCell *cell;
          GtkWidget *ev, *box, *lbl, *img;
          guint cn;

          cn = r * options.grid_data.cols + c;
          if (cn >= cnum)
            goto stop;

          cell = g_slist_nth_data (options.grid_data.cells, cn);

          ev = gtk_event_box_new ();

          box = gtk_box_new (options.common_data.orient, 2);
          gtk_widget_set_name (box, "yad-grid-cell");

          gtk_container_add (GTK_CONTAINER (ev), box);

          gtk_widget_set_hexpand (box, TRUE);
          gtk_widget_set_vexpand (box, TRUE);

          lbl = gtk_label_new (NULL);
          if (!options.data.no_markup)
            {
              gtk_label_set_markup_with_mnemonic (GTK_LABEL (lbl), cell->name);
              if (cell->tip)
                gtk_widget_set_tooltip_markup (box, cell->tip);
            }
          else
            {
              gtk_label_set_text_with_mnemonic (GTK_LABEL (lbl), cell->name);
              if (cell->tip)
                gtk_widget_set_tooltip_text (box, cell->tip);
            }
          gtk_label_set_xalign (GTK_LABEL (lbl), options.common_data.align);

          img = NULL;
          if (cell->icon)
            {
              GdkPixbuf *pb;

              if (options.grid_data.small_icons)
                pb = get_pixbuf (cell->icon, YAD_SMALL_ICON, FALSE);
              else
                pb = get_pixbuf (cell->icon, YAD_BIG_ICON, FALSE);

              if (pb)
                {
                  img = gtk_image_new_from_pixbuf (pb);
                  g_object_unref (pb);
                }
            }

          if (img)
            gtk_box_pack_start (GTK_BOX (box), img, TRUE, TRUE, 2);
          gtk_box_pack_start (GTK_BOX (box), lbl, TRUE, TRUE, 2);

          gtk_grid_attach (GTK_GRID (grid), ev, c, r, 1, 1);

          if (has_cb)
            {
              if (options.extra_data[cn])
                g_signal_connect (G_OBJECT (ev), "button-press-event", G_CALLBACK (cell_clicked), options.extra_data[cn]);
              else
                has_cb = FALSE;
            }
        }
    }

 stop:
  return grid;
}
