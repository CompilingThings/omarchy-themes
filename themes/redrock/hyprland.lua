local active_border_color = { colors = { "rgba(bc5215ff)", "rgba(205ea6ff)" }, angle = 45 }
local inactive_border_color = "rgba(cecdc3cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A soft warm shadow under the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(683b1540)",
      color_inactive = "rgba(00000000)",
    },
  },
})
