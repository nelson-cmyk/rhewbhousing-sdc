<?php
// Done by Subham dt.05-06-2025
function ddo_edit_form($form, &$form_state, $ddo_id_enc = '') {
    $ddo_id = decrypt_url($ddo_id_enc);
    $query = db_select('housing_ddo', 'hd')
        ->fields('hd', array('ddo_id', 'ddo_designation', 'ddo_address', 'ddo_code', 'is_active', 'treasury_id', 'district_code'))
        ->condition('hd.ddo_id', $ddo_id);

    $query->innerJoin('housing_treasury', 'ht', 'ht.treasury_id = hd.treasury_id');
    $query->innerJoin('housing_district', 'hds', 'hds.district_code = hd.district_code');

    $query->addField('ht', 'treasury_name');
    $query->addField('hds', 'district_name');

    $result = $query->execute()->fetchAssoc();

    if (!empty($result)) {
    // print_r($result);die;
        $optns1 = [];
        $treasury_query = db_select('housing_treasury', 't')
            ->fields('t', ['treasury_id', 'treasury_name'])
            ->execute();
        foreach ($treasury_query as $row) {
            $optns1[$row->treasury_id] = $row->treasury_name;
        }

        $optns2 = [];
        $district_query = db_select('housing_district', 'd')
            ->fields('d', ['district_code', 'district_name'])
            ->execute();
        foreach ($district_query as $row) {
            $optns2[$row->district_code] = $row->district_name;
        }

        $form['ddo_info'] = array(
            '#prefix' => '<div class="row">',
            '#suffix' => '</div>',
        );

        $form['ddo_info']['ddo_designation'] = array(
            '#title' => t('DDO Designation'),
            '#type' => 'textfield',
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div>',
            '#default_value' => $result['ddo_designation'],
            '#attributes' => ['class' => ['form-control']],
            '#required' => TRUE,
        );

        $form['ddo_info']['ddo_address'] = array(
            '#title' => t('DDO Address'),
            '#type' => 'textfield',
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div>',
            '#default_value' => $result['ddo_address'],
            '#attributes' => ['class' => ['form-control']],
            // '#required' => TRUE,
        );

        $form['ddo_info']['ddo_code'] = array(
            '#title' => t('DDO Code'),
            '#type' => 'textfield',
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div>',
            '#default_value' => $result['ddo_code'],
            '#attributes' => ['oninput' => "this.value=this.value.toUpperCase()", 'class' => ['form-control']],
            '#required' => TRUE,
        );

        $form['ddo_info']['is_active_radio'] = array(
            '#title' => t('DDO Activation Status'),
            '#type' => 'radios',
            '#options' => ['Y' => t('Active'), 'N' => t('Inactive')],
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div>',
            '#required' => TRUE,
            '#default_value' => $result['is_active'],
        );

        $form['ddo_info']['select_respective_treasury'] = array(
            '#title' => t('Respective Treasury'),
            '#type' => 'select',
            '#required' => TRUE,
            '#options' => $optns1,
            '#default_value' => $result['treasury_id'],
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div>',
        );

        $form['ddo_info']['select_district'] = array(
            '#title' => t('Select District'),
            '#type' => 'select',
            '#required' => TRUE,
            '#options' => $optns2,
            '#default_value' => $result['district_code'],
            '#prefix' => '<div class="col-md-4"><div class="form-floating">',
            '#suffix' => '</div></div></div>',
        );

        $form['hidden_textbx_ddo_id'] = array(
            '#type' => 'hidden',
            '#default_value' => $result['ddo_id']
        );

        $form['submit_cen'] = array(
            '#prefix' => '<br><br><br><br><br><div class="row"><div class="col-md-12 text-center">',
            '#suffix' => '</div></div>'
        );

        $form['submit_cen']['submit'] = array(
            '#type' => 'submit',
            '#value' => t('Save'),
            '#attributes' => array('class' => array('btn bg-primary btn-sm px-5 rounded-pill text-white fw-bolder')),
            '#submit' => array('ddo_edit_submit')
        );

        return $form;
    }
}

function ddo_edit_submit($from, &$form_state) {
    $values = $form_state['values'];
    $form_data = array();

    $form_data['ddo_designation']           =  trim($values['ddo_designation']);
    $form_data['ddo_address']               =  trim($values['ddo_address']) !== '' ? trim($values['ddo_address']) : NULL;
    $form_data['ddo_code']                  =  trim($values['ddo_code']);
    $form_data['is_active']                 =  trim($values['is_active_radio']);
    $form_data['treasury_id']               =  trim($values['select_respective_treasury']);
    $form_data['district_code']             =  trim($values['select_district']);

    // print_r($values);die;

    db_update('housing_ddo')
        ->fields($form_data)
        ->condition('ddo_id', $values['hidden_textbx_ddo_id'])
        ->execute();
    drupal_set_message(t('Record edited successfully.'));
    drupal_goto('ddo-list');
}